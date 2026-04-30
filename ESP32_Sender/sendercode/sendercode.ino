#include <WiFi.h>
#include <esp_now.h>

uint8_t mac[] = {0xFC,0xE8,0xC0,0xE0,0xF1,0x24};//change the mac address

typedef struct {
  int cmd;
} msg;

msg d;

int prev = -1;

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 16, -1);

  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t p = {};
  memcpy(p.peer_addr, mac, 6);
  p.channel = 0;
  p.encrypt = false;

  esp_now_add_peer(&p);
}

void loop() {

  if (Serial2.available()) {

    String s = Serial2.readStringUntil('\n');
    int k = s.indexOf(',');

    if (k != -1) {

      int val = s.substring(0, k).toInt();

      if (val != prev) {

        d.cmd = val;
        esp_now_send(mac, (uint8_t *) &d, sizeof(d));

        Serial.println(val);
        prev = val;
      }
    }
  }
}