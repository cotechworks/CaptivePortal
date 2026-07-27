#include <Arduino.h>
#include <CaptivePortal.h>

// Wi-Fiアクセスポイントのインスタンス生成
// "CaptivePortal-Test"はアクセスポイントのSSID
CaptivePortal captivePortal("CaptivePortal-Test");

static const char html_root[] PROGMEM = R"HTML(
<!DOCTYPE HTML>
<html lang="ja">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>パラメータ設定</title>
</head>
<body>
  <h1>パラメータ設定</h1>
  <form id="paramForm" action="/update" method="post">
    <label for="led_delay">LED PWM:</label>
    <input type="number" id="led_delay" name="led_delay" min="0" max="1000" value="0">
    <input type="submit" value="更新">
  </form>

  <script>
    document.addEventListener('DOMContentLoaded', function() {
      var form = document.getElementById('paramForm');
      form.addEventListener('submit', function(e) {
        e.preventDefault();
        var params = new URLSearchParams(new FormData(form)).toString();
        fetch(form.action, {
          method: 'POST',
          headers: {
            'Content-Type': 'application/x-www-form-urlencoded'
          },
          body: params
        }).then(function(response) {
          if (!response.ok) {
            response.text().then(function(t){ alert('更新失敗: '+t); });
          }
        }).catch(function(err) {
          alert('更新に失敗しました');
          console.error(err);
        });
      });
    });
  </script>
</body>
</html>
)HTML";

// 制御用変数
int led_delay = 500;

static void handleUpdate() {
  // フォームから送信された値を取得して制御用変数に反映
  if (captivePortal.server.hasArg("led_delay")) {
    led_delay = captivePortal.server.arg("led_delay").toInt();
  }
  // 非同期クライアント(fetch)向けに 200 OK を返す（リダイレクトは不要）
  captivePortal.server.send(200, "text/plain", "OK");

  // デバッグ用にシリアル出力
  Serial.printf("LED PWM updated: %d\n", led_delay);
}

void setup() {
  // シリアル通信の初期化
  Serial.begin(115200);

  // GPIOの初期化
  pinMode(LED_BUILTIN, OUTPUT);

  // Wi-Fiアクセスポイントの初期化
  captivePortal.init(html_root);
  captivePortal.server.on("/update", HTTP_POST, handleUpdate);
  captivePortal.begin();
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(led_delay);
  digitalWrite(LED_BUILTIN, LOW);
  delay(led_delay);
}

void loop1() {
  // Wi-Fiアクセスポイントのクライアント接続処理
  captivePortal.loop();
}