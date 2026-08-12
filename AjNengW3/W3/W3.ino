#include <WiFi.h> 
#include <WiFiClient.h>
#include <Arduino_JSON.h>

//ตั้งค่าWiFi SSID PASWORD
const char* ssid = "DESKTOP-8FSEVIK 9015";  //ใส่ชื่อWiFi 
const char* password = "75Hw:899";  //ใส่รหัสWiFi

String apiKey = "288819d5b821ba5e4018257624ba30bb";  // ใส่ API Key ของ OpenWeather
String city = "Bangkok,TH";  // ใส่ชื่อเมืองที่ต้องการดูสภาพอากาศ
String server = "api.openweathermap.org";
String units = "metric";  // ใช้ metric units สำหรับการแสดงอุณหภูมิเป็นองศาเซลเซียส

//ตั้งค่าURLที่ต้องการเรียกข้อมูล
const char* host = "192.168.137.1";  //ใส่โดเมนหรือIPของเซิร์ฟเวอร์ เปิดcmd แล้วใช้คำสั่ง ipconfig /all หาตัว IPv4 Address
const int httpPort = 1880;  //พอร์ทHTTP(ส่วนใหญ่จะใช้80)

//ตั้งค่าเส้นทางURL
String urlPath = "/analog"; //เส้นทางข้อมูลที่ต้องการดึงจากเซิร์ฟเวอร์

WiFiClient client;

void setup() {
   Serial.begin(115200); 
   WiFi.begin(ssid, password); 
   Serial.print("Connecting to WiFi"); 
   while (WiFi.status() != WL_CONNECTED) { 
    delay(1000); 
    Serial.print("."); 
    } 
    Serial.println(" Connected!"); 
    getWeatherData();
}

void loop() {

  getWeatherData();

  //วนลูปซ้ำถ้าต้องการอัพเดทข้อมูล
  delay(5000); //รอ
  if (WiFi.status() == WL_CONNECTED) { 
    Serial.println("Connecting to server...");

    //เชื่อมต่อไปยังเซิร์ฟเวอร์ที่ระบุ
    if (client.connect(host, httpPort)) { 
      Serial.println("Connected to server!");

      // สร้างคำขอ HTTP GET
      client.println("GET " + urlPath + " HTTP/1.1"); 
      client.println("Host: " + String(host)); 
      client.println("Connection: close"); 
      client.println(); // สิ้นสุดส่วน header ของคำขอ HTTP

      // อ่านการตอบกลับจากเซิร์ฟเวอร์
      while (client.connected() || client.available()) {
        if (client.available()) {
          String line = client.readStringUntil('\n');
          Serial.println(line);// แสดงผลการตอบกลับใน Serial Monitor
        }
      }
      client.stop();// ปิดการเชื่อมต่อกับเซิร์ฟเวอร์
    }
    else { 
      Serial.println("Connection to server failed"); 
      }
  }
  else { Serial.println("WiFi not connected"); 
  } 
}

void getWeatherData() {
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connecting to server...");
 
 if (client.connect(server.c_str(), 80)) { // เชื่อมต่อกับ OpenWeather API ที่พอร์ต 80 (HTTP)
 Serial.println("Connected to server!");
 // สร้างคำขอ GET ไปยัง OpenWeather
 String url = "/data/2.5/weather?q=" + city + "&appid=" + apiKey + "&units=" + units;
 Serial.print("Requesting URL: ");
 Serial.println(url);
 client.println("GET " + url + " HTTP/1.1");
 client.println("Host: " + String(server));
 client.println("Connection: close");
 client.println(); // สิ้นสุดคำขอ HTTP
 // รอรับการตอบกลับ
 String payload = "";
 while (client.connected() || client.available()) {
 if (client.available()) {
 String line = client.readStringUntil('\n');
 if (line == "\r") {
 break; // ส่วน header ของ HTTP สิ้นสุดแล้ว
 }
 }
 }
 // อ่านส่วน body ของการตอบกลับ (ข้อมูล JSON)
 while (client.available()) {
 payload += client.readString();
 }
Serial.println("Received payload:");
 Serial.println(payload); // แสดงข้อมูล JSON ที่ได้รับ
 JSONVar myObject = JSON.parse(payload);
 
 // JSON.typeof(jsonVar) can be used to get the type of the var
 if (JSON.typeof(myObject) == "undefined") {
 Serial.println("Parsing input failed!");
 return;
 }
 
 Serial.print("JSON object = ");
 Serial.println(myObject);
 Serial.print("Temperature: ");
 Serial.println(myObject["main"]["temp"]);
 Serial.print("Pressure: ");
 Serial.println(myObject["main"]["pressure"]);
 Serial.print("Humidity: ");
 Serial.println(myObject["main"]["humidity"]);
 Serial.print("Wind Speed: ");
 Serial.println(myObject["wind"]["speed"]);
 client.stop(); // จบการเชื่อมต่อ
 } else {
 Serial.println("Connection to server failed");
 }
 } else {
 Serial.println("WiFi not connected");
 }
}
