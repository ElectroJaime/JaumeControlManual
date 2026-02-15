/*
 * JaumeControlManual.h
 * Librería de control manual completo para robots ESP32
 * Incluye movimientos direccionales, ajuste de velocidades y control de servo
 * Autor: Jaime
 * Fecha: Febrero 2026
 */

#ifndef JaumeControlManual_h
#define JaumeControlManual_h

#include "Arduino.h"
#include <PCF8575.h>
#include <ESP32Servo.h>
#include <WebServer.h>

class JaumeControlManual {
  public:
    // Constructor
    JaumeControlManual(PCF8575* expansor, WebServer* servidor, Servo* servoObj);
    
    // ==================== CONFIGURACIÓN ====================
    void configurarPines(int in1, int in2, int in3, int in4, 
                        int in5, int in6, int in7, int in8,
                        int ena, int enb, int enc, int end);
    
    void configurarServo(int pin, int* posActual);
    
    void configurarVelocidades(int* velNormal, int* velGiro);
    
    // ==================== FUNCIONES DE MOTOR (Privadas expuestas como públicas) ====================
    void motorDelante(int mIN1, int mIN2, int mIN3, int mIN4, int dutyCycle);
    void motorAtras(int mIN5, int mIN6, int mIN7, int mIN8, int dutyCycle);
    
    // ==================== MOVIMIENTOS DIRECCIONALES ====================
    void arribaIzquierda();    // HFL
    void arriba();             // HFO
    void arribaDerecha();      // HFR
    void izquierda();          // HLE
    void centro();             // HCE (parar)
    void derecha();            // HRI
    void atrasIzquierda();     // HRL
    void atras();              // HRE
    void atrasDerecha();       // HRR
    void girarIzquierda();     // HTL
    void parar();              // HST
    void girarDerecha();       // HTR
    
    // ==================== AJUSTE DE VELOCIDADES ====================
    void bajarVelocidadGiro();    // HGD
    void subirVelocidadGiro();    // HGU
    void bajarVelocidad();        // HVD
    void subirVelocidad();        // HVU
    
    // ==================== CONTROL SERVO CÁMARA ====================
    void servoCentro();       // HSC
    void servoIzquierda();    // HSL
    void servoDerecha();      // HSR
    
    // ==================== REGISTRAR RUTAS HTTP ====================
    void registrarRutasHTTP();
    
  private:
    PCF8575* _pcf;
    WebServer* _server;
    Servo* _servo;
    
    // Pines de control motores
    int _IN1, _IN2, _IN3, _IN4;
    int _IN5, _IN6, _IN7, _IN8;
    int _ENA, _ENB, _ENC, _END;
    
    // Servo
    int _servoPin;
    int* _servoPosActual;
    
    // Velocidades (punteros para modificar variables externas)
    int* _dutyCycle;
    int* _velgiro;
};

#endif
