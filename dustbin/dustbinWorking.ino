#include <ESP32Servo.h>
#include <WiFi.h>
#include <LiquidCrystal_I2C.h>

const char* ap_ssid = "dustbin";
const char* ap_password = "kachra2000";  // Must be at least 8 characters

WiFiServer server(8080);
WiFiClient client;

IPAddress local_ip(192, 168, 10, 4);  // Custom IP for the ESP32
IPAddress gateway(192, 168, 10, 4);   // Gateway (must match local_ip)
IPAddress subnet(255, 255, 255, 0);

// Servo servo1; // upar wala // HUMEII NAHI CHAIYE AB
Servo servo2;  // niche wala
Servo servo3;  // flap

// int motor1Pin= 16;
int motor2Pin = 17;
int motor3Pin = 18;


int delay_time = 1000;

String Command;

int lcdColumns = 16;
int lcdRows = 2;

LiquidCrystal_I2C lcd(0x27, lcdColumns, lcdRows);


void setup() {
  pinMode(2, OUTPUT);

  Serial.begin(115200);
  delay(1000);

  // 1. Start the ESP32 Access Point
  Serial.println("Starting Access Point...");
  WiFi.softAP(ap_ssid, ap_password);

  // 2. Print the ESP32's AP IP address (usually 192.168.4.1)
  if (WiFi.softAPConfig(local_ip, gateway, subnet)) {
    Serial.println("Custom IP configured successfully!");
  } else {
    Serial.println("Failed to configure custom IP.");
  }

  // 3. Verify the active IP address
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  // 3. Start the TCP server
  server.begin();
  Serial.println("Server started on port 8080. Connect your laptop to ESP32");

  ESP32PWM::allocateTimer(0);

  // servo1.setPeriodHertz(50);
  servo2.setPeriodHertz(50);
  servo3.setPeriodHertz(50);

  // servo1.attach(motor1Pin, 500, 2400);
  servo2.attach(motor2Pin, 500, 2400);
  servo3.attach(motor3Pin, 500, 2400);

  lcd.init();
  lcd.backlight();
}

void loop() {
  //digitalWrite(2,HIGH);

  lcd.setCursor(0, 1);
  if (!client || !client.connected()) {
    client = server.available();
    if (client) {
      Serial.println("Laptop connected to AP!");
      client.println("Hello from ESP32 Access Point!");
      lcd.clear();
      delay(1000);
      lcd.print("This looks Great");
      delay(2000);
      lcd.clear();
    }
  }

  lcd.print("I am hungry");
  // Send and receive messages
  if (client && client.connected()) {
    if (client.available()) {

      // taking command at starting{}
      Command = client.readStringUntil('\n');
      Command.trim();
      Serial.print("[RECEIVED as starting]: ");
      Serial.println(Command);
      // if command equals 0 then the camera will send data to the laptop
    }
    delay(10);
  }

  

  // initializing motors
  servo3.write(90);
  servo2.write(90);


  // After getting instruction from AI
  Serial.println(Command);
  if (Command == "1") {
    lcd.clear();
    lcd.print("WOW!! PAPER!!");
    servo3.write(180);
    delay(delay_time);
    servo3.write(90);
    delay(delay_time);
    lcd.clear();
    lcd.print("Yumm Yumm!!!");
    delay(5000);
    lcd.clear();
  } else if (Command == "2") {
    lcd.clear();
    lcd.print("WOW!! PLASTIC!!");
    // for (int i = 90; i <= 180; i++) {
    //   servo2.write(i);
    //   delay(50);
    // }
    servo2.write(180);
    delay(delay_time);
    servo3.write(180);
    delay(delay_time);
    servo3.write(90);
    delay(delay_time);
    // for (int i = 180; i >= 90; i--) {
    //   servo2.write(i);
    //   delay(50);
    // }
    servo2.write(90);
    delay(delay_time);

    lcd.clear();
    lcd.print("Yumm Yumm!!!");
    delay(5000);
    lcd.clear();
  } else if (Command == "3") {
    lcd.clear();
    lcd.print("WOW!! GLASS!!");
    // for (int i = 90; i >= 0; i--) {
    //   servo2.write(i);
    //   delay(50);
    // }
    servo2.write(0);
    delay(delay_time);
    servo3.write(0);
    delay(delay_time);
    servo3.write(90);
    delay(delay_time);
    // for (int i = 0; i <= 90; i++) {
    //   servo2.write(i);
    //   delay(50);
    // }
    servo2.write(90);
    delay(delay_time);

    lcd.clear();
    lcd.print("Yumm Yumm!!!");
    delay(5000);
    lcd.clear();
  } else if (Command == "4") {
    lcd.clear();
    lcd.print("WOW!! ORGANIC!!");
    servo3.write(0);
    delay(delay_time);
    servo3.write(90);
    delay(delay_time);

    lcd.clear();
    lcd.print("Yumm Yumm!!!");
    delay(5000);
    lcd.clear();
  }
  Command = "0";


  delay(1000);
}
