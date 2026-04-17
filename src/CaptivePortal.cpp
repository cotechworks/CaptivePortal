#include "CaptivePortal.h"

// コンストラクタで server をポート80で初期化。SSID/パスワードを保存。
CaptivePortal::CaptivePortal( const String& ssid, const String& password ) : server( 80 )
{
  _ssid = ssid;
  _password = password;
}

CaptivePortal::CaptivePortal( const String& ssid ) : server( 80 )
{
  _ssid = ssid;
  _password = "";
}

// " http://192.168.46.1/ "
void CaptivePortal::handleRoot( String html )
{
  server.sendHeader( "Cache-Control", "no-cache, no-store, must-revalidate" );
  server.sendHeader( "Pragma", "no-cache" );
  server.sendHeader( "Expires", "-1" );
  server.send( 200, "text/html", html );
  Serial.println( "A client access to ROOT." );
}

// " http://192.168.46.1/redirect "
void CaptivePortal::handleRedirect()
{
  server.sendHeader( "Cache-Control", "no-cache, no-store, must-revalidate" );
  server.sendHeader( "Pragma", "no-cache" );
  server.sendHeader( "Expires", "-1" );
  server.send( 200, "text/html", String( html_CaptivePortal ) );
  Serial.println( "A client access to REDIRECT Page." );
}

// All not found page in " http://192.168.46.1/ " domain.
void CaptivePortal::handleNotFound()
{
  // String redirectPage = "http://" + WiFi.localIP().toString() + "/redirect";

  // 詳細ログを出力して、どのURI/クライアントからのリクエストか追跡しやすくする
  Serial.print( "NotFound request: " );
  Serial.println( server.uri() );
  Serial.print( "Client IP: " );
  Serial.println( server.client().remoteIP().toString() );
  Serial.print( "Host header: " );
  Serial.println( server.hostHeader() );
  Serial.print( "Method (numeric): " );
  Serial.println( (int)server.method() );
  // クエリ/POST引数があれば表示
  int argcnt = server.args();
  if( argcnt > 0 ) {
    Serial.print( "Args(" );
    Serial.print( argcnt );
    Serial.println( "):" );
    for( int i = 0; i < argcnt; i++ ) {
      Serial.print( "  " );
      Serial.print( server.argName( i ) );
      Serial.print( ": " );
      Serial.println( server.arg( i ) );
    }
  }

  server.sendHeader( "Location", "/" );
  server.sendHeader( "Cache-Control", "no-cache, no-store, must-revalidate" );
  server.sendHeader( "Pragma", "no-cache" );
  server.sendHeader( "Expires", "-1" );
  server.send( 302, "text/plain", "" );
  Serial.println( "A client access to NotFound Page." );
}

// Wi-FiのセットアップとWebサーバーのルーティング設定
void CaptivePortal::init( const String& html )
{
  WiFi.mode( WIFI_AP );
  IPAddress ipAdr = IPAddress( 192, 168, 46, 1 );
  IPAddress ipSubnet = IPAddress( 255, 255, 255, 0 );
  WiFi.softAPConfig( ipAdr, ipAdr, ipSubnet );
  if( _password == "" ) {
    WiFi.softAP( _ssid.c_str() );
  } else {
    WiFi.softAP( _ssid.c_str(), _password.c_str() );
  }

  // キャプティブポータルは未検出ページをhandleNotFound()にリダイレクト
  this->_dnsServer.start( DNS_PORT, "*", ipAdr );
  delay( 500 );

  // メンバ関数を呼び出すラムダを登録
  server.on( "/", [this, html]() { this->handleRoot( html ); } );
  server.on( "/redirect", [this]() { this->handleRedirect(); } );
  server.onNotFound( [this]() { this->handleNotFound(); } );
}

void CaptivePortal::begin() { server.begin(); }

void CaptivePortal::loop()
{
  _dnsServer.processNextRequest();
  server.handleClient();
}