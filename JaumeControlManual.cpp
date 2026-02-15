/*
 * JaumeControlManual.cpp
 * Implementación del control manual completo
 */

#include "JaumeControlManual.h"

// Función auxiliar para mover servo suavemente
void moverServoSuave(Servo* servo, int posActual, int posObjetivo, int pinServo) {
  if (!servo->attached()) {
    servo->setPeriodHertz(50);
    servo->attach(pinServo, 600, 2400);
    delay(50);
  }
  
  int paso = 3;
  
  if (posActual < posObjetivo) {
    for(int pos = posActual; pos <= posObjetivo; pos += paso) {
      servo->write(pos);
      delay(15);
    }
  } else {
    for(int pos = posActual; pos >= posObjetivo; pos -= paso) {
      servo->write(pos);
      delay(15);
    }
  }
  
  servo->write(posObjetivo);
  delay(15);
}

// Constructor
JaumeControlManual::JaumeControlManual(PCF8575* expansor, WebServer* servidor, Servo* servoObj) {
  _pcf = expansor;
  _server = servidor;
  _servo = servoObj;
}

// ==================== CONFIGURACIÓN ====================
void JaumeControlManual::configurarPines(int in1, int in2, int in3, int in4, 
                                         int in5, int in6, int in7, int in8,
                                         int ena, int enb, int enc, int end) {
  _IN1 = in1;
  _IN2 = in2;
  _IN3 = in3;
  _IN4 = in4;
  _IN5 = in5;
  _IN6 = in6;
  _IN7 = in7;
  _IN8 = in8;
  _ENA = ena;
  _ENB = enb;
  _ENC = enc;
  _END = end;
}

void JaumeControlManual::configurarServo(int pin, int* posActual) {
  _servoPin = pin;
  _servoPosActual = posActual;
}

void JaumeControlManual::configurarVelocidades(int* velNormal, int* velGiro) {
  _dutyCycle = velNormal;
  _velgiro = velGiro;
}

// ==================== FUNCIONES DE MOTOR ====================
void JaumeControlManual::motorDelante(int mIN1, int mIN2, int mIN3, int mIN4, int dutyCycle) {
  // DEBUG: Descomentar para diagnosticar
  // Serial.print("motorDelante: ");
  // Serial.print(mIN1); Serial.print(",");
  // Serial.print(mIN2); Serial.print(",");
  // Serial.print(mIN3); Serial.print(",");
  // Serial.print(mIN4); Serial.print(" PWM:");
  // Serial.println(dutyCycle);
  
  _pcf->digitalWrite(_IN1, mIN1);
  _pcf->digitalWrite(_IN2, mIN2);
  _pcf->digitalWrite(_IN3, mIN3);
  _pcf->digitalWrite(_IN4, mIN4);
  ledcWrite(_ENA, dutyCycle);
  ledcWrite(_ENB, dutyCycle);
}

void JaumeControlManual::motorAtras(int mIN5, int mIN6, int mIN7, int mIN8, int dutyCycle) {
  // DEBUG: Descomentar para diagnosticar
  // Serial.print("motorAtras: ");
  // Serial.print(mIN5); Serial.print(",");
  // Serial.print(mIN6); Serial.print(",");
  // Serial.print(mIN7); Serial.print(",");
  // Serial.print(mIN8); Serial.print(" PWM:");
  // Serial.println(dutyCycle);
  
  _pcf->digitalWrite(_IN5, mIN5);
  _pcf->digitalWrite(_IN6, mIN6);
  _pcf->digitalWrite(_IN7, mIN7);
  _pcf->digitalWrite(_IN8, mIN8);
  ledcWrite(_ENC, dutyCycle);
  ledcWrite(_END, dutyCycle);
}

// ==================== MOVIMIENTOS DIRECCIONALES ====================

void JaumeControlManual::arribaIzquierda() {
  Serial.println("ARRIBA_IZQ");
  motorDelante(1, 0, 0, 0, *_dutyCycle - 30);
  motorAtras(1, 0, 0, 0, *_dutyCycle - 30);
  _server->send(200);
}

void JaumeControlManual::arriba() {
  Serial.println("ARRIBA");
  motorDelante(1, 0, 1, 0, *_dutyCycle);
  motorAtras(1, 0, 1, 0, *_dutyCycle);
  _server->send(200);
}

void JaumeControlManual::arribaDerecha() {
  Serial.println("ARRIBA_DER");
  motorDelante(0, 0, 1, 0, *_dutyCycle - 30);
  motorAtras(0, 0, 1, 0, *_dutyCycle - 30);
  _server->send(200);
}

void JaumeControlManual::izquierda() {
  Serial.println("IZQ");
  motorDelante(1, 0, 0, 1, *_velgiro);
  motorAtras(1, 0, 0, 1, *_velgiro);
  _server->send(200);
}

void JaumeControlManual::centro() {
  Serial.println("CENTRO");
  _server->send(200);
}

void JaumeControlManual::derecha() {
  Serial.println("DER");
  motorDelante(0, 1, 1, 0, *_velgiro);
  motorAtras(0, 1, 1, 0, *_velgiro);
  _server->send(200);
}

void JaumeControlManual::atrasIzquierda() {
  Serial.println("ATRAS_IZQ");
  motorDelante(0, 0, 0, 1, *_dutyCycle - 30);
  motorAtras(0, 0, 0, 1, *_dutyCycle - 30);
  _server->send(200);
}

void JaumeControlManual::atras() {
  Serial.println("ATRAS");
  motorDelante(0, 1, 0, 1, *_dutyCycle);
  motorAtras(0, 1, 0, 1, *_dutyCycle);
  _server->send(200);
}

void JaumeControlManual::atrasDerecha() {
  Serial.println("ATRAS_DER");
  motorDelante(0, 1, 0, 0, *_dutyCycle - 30);
  motorAtras(0, 1, 0, 0, *_dutyCycle - 30);
  _server->send(200);
}

void JaumeControlManual::girarIzquierda() {
  Serial.println("GIRO_IZQ");
  motorDelante(1, 0, 0, 1, *_velgiro);
  motorAtras(0, 1, 1, 0, *_velgiro);
  _server->send(200);
}

void JaumeControlManual::parar() {
  Serial.println("STOP");
  motorDelante(0, 0, 0, 0, 0);
  motorAtras(0, 0, 0, 0, 0);
  _server->send(200);
}

void JaumeControlManual::girarDerecha() {
  Serial.println("GIRO_DER");
  motorDelante(0, 1, 1, 0, *_velgiro);
  motorAtras(1, 0, 0, 1, *_velgiro);
  _server->send(200);
}

// ==================== AJUSTE DE VELOCIDADES ====================

void JaumeControlManual::bajarVelocidadGiro() {
  Serial.print("BAJAR GIRO  ");
  if (*_velgiro >= 150) {
    *_velgiro = *_velgiro - 5;
  } else {
    *_velgiro = 140;
  }
  Serial.println(*_velgiro);
  _server->send(200);
}

void JaumeControlManual::subirVelocidadGiro() {
  Serial.print("SUBIR GIRO  ");
  if (*_velgiro <= 240) {
    *_velgiro = *_velgiro + 5;
  } else {
    *_velgiro = 250;
  }
  Serial.println(*_velgiro);
  _server->send(200);
}

void JaumeControlManual::bajarVelocidad() {
  Serial.println("BAJAR VELOCIDAD");
  if (*_dutyCycle >= 145) {
    *_dutyCycle = *_dutyCycle - 5;
  } else {
    *_dutyCycle = 140;
  }
  Serial.println(*_dutyCycle);
  _server->send(200);
}

void JaumeControlManual::subirVelocidad() {
  Serial.println("SUBIR VELOCIDAD");
  if (*_dutyCycle <= 245) {
    *_dutyCycle = *_dutyCycle + 5;
  } else {
    *_dutyCycle = 250;
  }
  Serial.println(*_dutyCycle);
  _server->send(200);
}

// ==================== CONTROL SERVO CÁMARA ====================

void JaumeControlManual::servoCentro() {
  Serial.println("SERVO CENTRO");
  if (!_servo->attached()) {
    _servo->setPeriodHertz(50);
    _servo->attach(_servoPin, 600, 2400);
  }
  int posDegrees = 90;
  Serial.println(posDegrees);
  moverServoSuave(_servo, *_servoPosActual, posDegrees, _servoPin);
  *_servoPosActual = posDegrees;
  _server->send(200);
}

void JaumeControlManual::servoIzquierda() {
  Serial.println("SERVO IZQ");
  if (!_servo->attached()) {
    _servo->setPeriodHertz(50);
    _servo->attach(_servoPin, 600, 2400);
  }
  int posDegrees = *_servoPosActual;
  if (posDegrees <= 160) {
    posDegrees = posDegrees + 15;
  } else {
    posDegrees = 175;
  }
  Serial.println(posDegrees);
  moverServoSuave(_servo, *_servoPosActual, posDegrees, _servoPin);
  *_servoPosActual = posDegrees;
  _server->send(200);
}

void JaumeControlManual::servoDerecha() {
  Serial.println("SERVO DER");
  if (!_servo->attached()) {
    _servo->setPeriodHertz(50);
    _servo->attach(_servoPin, 600, 2300);
  }
  int posDegrees = *_servoPosActual;
  if (posDegrees >= 25) {
    posDegrees = posDegrees - 15;
  } else {
    posDegrees = 10;
  }
  Serial.println(posDegrees);
  moverServoSuave(_servo, *_servoPosActual, posDegrees, _servoPin);
  *_servoPosActual = posDegrees;
  _server->send(200);
}

// ==================== REGISTRAR RUTAS HTTP ====================
void JaumeControlManual::registrarRutasHTTP() {
  _server->on("/FL", [this]() { this->arribaIzquierda(); });
  _server->on("/FO", [this]() { this->arriba(); });
  _server->on("/FR", [this]() { this->arribaDerecha(); });
  _server->on("/LE", [this]() { this->izquierda(); });
  _server->on("/CE", [this]() { this->centro(); });
  _server->on("/RI", [this]() { this->derecha(); });
  _server->on("/RL", [this]() { this->atrasIzquierda(); });
  _server->on("/RE", [this]() { this->atras(); });
  _server->on("/RR", [this]() { this->atrasDerecha(); });
  _server->on("/TL", [this]() { this->girarIzquierda(); });
  _server->on("/ST", [this]() { this->parar(); });
  _server->on("/TR", [this]() { this->girarDerecha(); });
  _server->on("/GD", [this]() { this->bajarVelocidadGiro(); });
  _server->on("/GU", [this]() { this->subirVelocidadGiro(); });
  _server->on("/VD", [this]() { this->bajarVelocidad(); });
  _server->on("/VU", [this]() { this->subirVelocidad(); });
  _server->on("/SC", [this]() { this->servoCentro(); });
  _server->on("/SL", [this]() { this->servoIzquierda(); });
  _server->on("/SR", [this]() { this->servoDerecha(); });
}
