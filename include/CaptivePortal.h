#include <Arduino.h>
#include <DNSServer.h>
#include <WebServer.h>
#include <WiFi.h>
#include <WiFiClient.h>

// デフォルトのSSIDとパスワード
#ifndef STASSID
#define STASSID "My-SoftAP"
#define STAPSK  ""
#endif

const byte DNS_PORT = 53;

typedef enum response_type {
  RESPONSE_OK = 200,
  RESPONSE_BAD_REQUEST = 400,
  RESPONSE_INTERNAL_SERVER_ERROR = 500
} ResponseType;

class CaptivePortal
{
 public:
  CaptivePortal( const String& ssid, const String& password );
  CaptivePortal( const String& ssid );
  void handleRoot( String html = "このページはルートです。\r\n" );
  void handleRedirect();
  void handleNotFound();
  void init( const String& html );
  void begin();
  void loop();
  void sendResponseJson( ResponseType responseType, const String& json );
  WebServer server;

 private:
  DNSServer _dnsServer;
  String _ssid;
  String _password;
};

static const char html_CaptivePortal[] PROGMEM = R"HTML(
<!DOCTYPE HTML>
<html lang="ja">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>キャプティブポータル</title>
  <style>
    body{font-family:Arial,Helvetica,sans-serif;text-align:center;}
    .button{display:inline-block;padding:10px 20px;font-size:20px;cursor:pointer;text-align:center;text-decoration:none;outline:none;color:#fff;background-color:#4CAF50;border:none;border-radius:15px;box-shadow:0 9px #999;}
    .button:hover{background-color:#3e8e41;}
    .button:active{background-color:#3e8e41;box-shadow:0 5px #666;transform:translateY(4px);}
  </style>
</head>
<body>
  <p>操作画面に入るには以下のボタンをクリックしてください。</p>
  <a href="/" class="button">操作画面へ</a>
</body>
</html>
)HTML";