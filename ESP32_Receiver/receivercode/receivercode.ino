#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>

Servo s;

typedef struct {
  int cmd;
} msg;

msg d;

int prev = -1;

void recv(const esp_now_recv_info *i, const uint8_t *data, int len) {

  memcpy(&d, data, sizeof(d));

  int v = d.cmd;

  if (v != prev) {

    if (v == 1) {
      s.write(70);
      Serial.println("open");
    } 
    else if (v == 0) {
      s.write(110);
      Serial.println("close");
    }

    prev = v;
  }
}

void setup() {

  Serial.begin(115200);

  s.attach(18);
  s.write(90);

  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_register_recv_cb(recv);

  Serial.println("ready");
}

void loop() {}