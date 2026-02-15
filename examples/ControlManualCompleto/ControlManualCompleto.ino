/*
 * Ejemplo completo de uso de la librería JaumeControlManual
 * Control de robot vía WiFi con todas las funciones
 */

#include <Wire.h>
#include <PCF8575.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <WebServer.h>
#include <JaumeControlManual.h>

// ==================== WIFI ====================
const char* ssid = "COCHES_JAUME";
const char* password = "12345678";

// ==================== OBJETOS ====================
PCF8575 pcf8575(0x20);
WebServer serverweb(80);
Servo servo1;

// Crear objeto de control manual
JaumeControlManual control(&pcf8575, &serverweb, &servo1);

// ==================== PINES PCF8575 ====================
#define IN1 P0
#define IN2 P1
#define IN3 P2
#define IN4 P3
#define IN5 P4
#define IN6 P5
#define IN7 P6
#define IN8 P7

// ==================== PINES PWM ====================
#define ENA 41
#define ENB 42
#define ENC 2
#define END 1

// ==================== SERVO ====================
#define servoPin 4
int servo_pos_actual = 90;

// ==================== VELOCIDADES ====================
int dutyCycle = 180;
int velgiro = 180;

void setup() {
  Serial.begin(115200);
  
  // ==================== INICIAR I2C ====================
  Wire.begin(40, 39);
  
  // ==================== INICIAR PCF8575 ====================
  pcf8575.begin();
  pcf8575.pinMode(P0, OUTPUT);
  pcf8575.pinMode(P1, OUTPUT);
  pcf8575.pinMode(P2, OUTPUT);
  pcf8575.pinMode(P3, OUTPUT);
  pcf8575.pinMode(P4, OUTPUT);
  pcf8575.pinMode(P5, OUTPUT);
  pcf8575.pinMode(P6, OUTPUT);
  pcf8575.pinMode(P7, OUTPUT);
  
  // ==================== CONFIGURAR PWM ====================
  ledcAttach(ENA, 30000, 8);
  ledcAttach(ENB, 30000, 8);
  ledcAttach(ENC, 30000, 8);
  ledcAttach(END, 30000, 8);
  
  ledcWrite(ENA, dutyCycle);
  ledcWrite(ENB, dutyCycle);
  ledcWrite(ENC, dutyCycle);
  ledcWrite(END, dutyCycle);
  
  // ==================== CONFIGURAR LIBRERÍA ====================
  // Configurar pines de motores
  control.configurarPines(IN1, IN2, IN3, IN4, IN5, IN6, IN7, IN8,
                         ENA, ENB, ENC, END);
  
  // Configurar servo (pin y puntero a posición actual)
  control.configurarServo(servoPin, &servo_pos_actual);
  
  // Configurar velocidades (punteros a variables)
  control.configurarVelocidades(&dutyCycle, &velgiro);
  
  // ==================== REGISTRAR RUTAS HTTP ====================
  // Esta función registra automáticamente todas las rutas:
  // /FL, /FO, /FR, /LE, /CE, /RI, /RL, /RE, /RR, /TL, /ST, /TR
  // /GD, /GU, /VD, /VU, /SC, /SL, /SR
  control.registrarRutasHTTP();
  
  // ==================== CONECTAR WIFI ====================
  Serial.println("Conectando a WiFi...");
  WiFi.setTxPower(WIFI_POWER_19_5dBm);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    rgbLedWrite(38, 30, 0, 20);
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWiFi conectado!");
  Serial.println(WiFi.localIP());
  rgbLedWrite(38, 0, 10, 0);
  
  // ==================== INICIAR SERVIDOR ====================
  serverweb.begin();
  
  // ==================== INICIALIZAR SERVO ====================
  servo1.setPeriodHertz(50);
  servo1.attach(servoPin, 600, 2400);
  servo1.write(90);
  delay(500);
  
  Serial.println("\n=== ROBOT LISTO - Control Manual Activado ===");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  serverweb.handleClient();
  
  // Aquí puedes añadir otras funcionalidades
  // La librería se encarga de gestionar todas las peticiones HTTP
}
