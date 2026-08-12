#include <WiFiS3.h>
#include <WiFiClient.h>

// ตั้งค่า WiFi ของคุณ
const char* ssid = "DESKTOP-8FSEVIK 9015";  //ใส่ชื่อWiFi 
const char* password = "75Hw:899";  //ใส่รหัสWiFi

// ตั้งค่า Server (เครื่องที่รัน Node-RED)
const char* host = "192.168.137.1";  // 👉 ใส่ IP ของคอมคุณ (เช็คจาก ipconfig)
const int httpPort = 1880;          // Node-RED ใช้ port 1880
String urlPath = "/analog";         // API ที่สร้างใน Node-RED

// LED Pin (ใช้ LED บนบอร์ดได้เลย เช่น LED_BUILTIN)
const int ledPin = 13;

WiFiClient client;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  // เชื่อมต่อ WiFi
  Serial.print("Connecting to WiFi ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println(" Connected!");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connecting to Node-RED server...");

    if (client.connect(host, httpPort)) {
      Serial.println("Connected to server!");

      // ส่งคำขอ HTTP GET
      client.println("GET " + urlPath + " HTTP/1.1");
      client.println("Host: " + String(host));
      client.println("Connection: close");
      client.println();

      // อ่านการตอบกลับจาก Node-RED
      String response = "";
      while (client.connected() || client.available()) {
        if (client.available()) {
          String line = client.readStringUntil('\n');
          response += line;
        }
      }
      client.stop();

      // แสดงข้อความตอบกลับทั้งหมด
      Serial.println("Response:");
      Serial.println(response);

      // ตรวจสอบว่ามี "ON" หรือ "OFF"
      if (response.indexOf("ON") > 0) {
        digitalWrite(ledPin, HIGH);   // LED ติด
        Serial.println("LED ON");
      } else if (response.indexOf("OFF") > 0) {
        digitalWrite(ledPin, LOW);    // LED ดับ
        Serial.println("LED OFF");
      }

    } else {
      Serial.println("Connection to server failed");
    }
  } else {
    Serial.println("WiFi not connected");
  }

  delay(5000); // รอ 5 วิ แล้วลองใหม่
}