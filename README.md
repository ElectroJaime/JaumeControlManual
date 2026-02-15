# JaumeControlManual

Librería completa de control manual para robots móviles ESP32 con control WiFi.

## Descripción

Esta librería proporciona un sistema completo de control manual para robots móviles controlados vía WiFi. Incluye 12 movimientos direccionales, ajuste dinámico de velocidades en tiempo real, control de servo para cámara y registro automático de rutas HTTP para control desde App Inventor o navegador web.

## Características

✅ **12 Movimientos direccionales:**
- Adelante (centro, izquierda, derecha)
- Atrás (centro, izquierda, derecha)
- Lateral (izquierda, derecha)
- Giros sobre el eje (izquierda, derecha)
- Parar

✅ **Ajuste de velocidades en tiempo real:**
- Aumentar/Disminuir velocidad de marcha
- Aumentar/Disminuir velocidad de giro
- Rangos de seguridad (140-250)

✅ **Control de servo para cámara:**
- Movimiento suave sin saltos
- Izquierda, Centro, Derecha
- Rango 10°-175°

✅ **Integración WiFi:**
- Registro automático de 19 rutas HTTP
- Compatible con App Inventor
- Control desde navegador web

## Instalación

1. Descarga la carpeta `JaumeControlManual`
2. Copia la carpeta en tu directorio de librerías de Arduino:
   - Windows: `Documentos/Arduino/libraries/`
   - Linux/Mac: `~/Arduino/libraries/`
3. Reinicia el IDE de Arduino

## Dependencias

Instalar desde el Gestor de Librerías de Arduino:
- **PCF8575** (autor: Renzo Mischianti)
- **ESP32Servo** (versión para ESP32)
- **WebServer** (incluida en el core ESP32)
- **Wire** (incluida por defecto)

## Uso básico

```cpp
#include <JaumeControlManual.h>

PCF8575 pcf8575(0x20);
WebServer serverweb(80);
Servo servo1;
JaumeControlManual control(&pcf8575, &serverweb, &servo1);

int dutyCycle = 180;
int velgiro = 180;
int servo_pos_actual = 90;

void setup() {
  // Configurar pines
  control.configurarPines(P0, P1, P2, P3, P4, P5, P6, P7,
                         ENA, ENB, ENC, END);
  
  // Configurar servo
  control.configurarServo(servoPin, &servo_pos_actual);
  
  // Configurar velocidades
  control.configurarVelocidades(&dutyCycle, &velgiro);
  
  // Registrar todas las rutas HTTP automáticamente
  control.registrarRutasHTTP();
  
  serverweb.begin();
}

void loop() {
  serverweb.handleClient();
}
```

## Funciones disponibles

### Configuración (llamar en setup)

#### `configurarPines(in1-in8, ena, enb, enc, end)`
Configura los pines del PCF8575 y PWM.

```cpp
control.configurarPines(P0, P1, P2, P3, P4, P5, P6, P7,
                       ENA, ENB, ENC, END);
```

#### `configurarServo(pin, *posActual)`
Configura el pin del servo y el puntero a la variable de posición.

```cpp
int servo_pos_actual = 90;
control.configurarServo(4, &servo_pos_actual);
```

#### `configurarVelocidades(*velNormal, *velGiro)`
Configura punteros a las variables de velocidad.

```cpp
int dutyCycle = 180;
int velgiro = 180;
control.configurarVelocidades(&dutyCycle, &velgiro);
```

#### `registrarRutasHTTP()`
Registra automáticamente las 19 rutas HTTP en el servidor web.

**Rutas registradas:**
- `/FL` - Arriba Izquierda
- `/FO` - Arriba
- `/FR` - Arriba Derecha
- `/LE` - Izquierda
- `/CE` - Centro (parar)
- `/RI` - Derecha
- `/RL` - Atrás Izquierda
- `/RE` - Atrás
- `/RR` - Atrás Derecha
- `/TL` - Giro Izquierda
- `/ST` - Stop
- `/TR` - Giro Derecha
- `/GD` - Bajar velocidad giro
- `/GU` - Subir velocidad giro
- `/VD` - Bajar velocidad
- `/VU` - Subir velocidad
- `/SC` - Servo Centro
- `/SL` - Servo Izquierda
- `/SR` - Servo Derecha

### Movimientos direccionales

```cpp
control.arriba();           // Adelante
control.atras();           // Atrás
control.arribaIzquierda(); // Diagonal adelante-izquierda
control.arribaDerecha();   // Diagonal adelante-derecha
control.izquierda();       // Lateral izquierda
control.derecha();         // Lateral derecha
control.girarIzquierda();  // Giro sobre eje
control.girarDerecha();    // Giro sobre eje
control.parar();           // Detener
```

### Ajuste de velocidades

```cpp
control.subirVelocidad();      // Aumenta dutyCycle +5
control.bajarVelocidad();      // Disminuye dutyCycle -5
control.subirVelocidadGiro();  // Aumenta velgiro +5
control.bajarVelocidadGiro();  // Disminuye velgiro -5
```

**Límites automáticos:**
- dutyCycle: 140-250
- velgiro: 140-250

### Control de servo

```cpp
control.servoCentro();     // Posición 90°
control.servoIzquierda();  // +15° (máx 175°)
control.servoDerecha();    // -15° (mín 10°)
```

## Integración con App Inventor

La librería está diseñada para funcionar perfectamente con App Inventor. Ejemplo de bloques:

```
Cuando Botón_Adelante.Click:
  llamar Web1.Url ← "http://192.168.4.1/FO"
  llamar Web1.Get
  
Cuando Botón_VelocidadMas.Click:
  llamar Web1.Url ← "http://192.168.4.1/VU"
  llamar Web1.Get
```

## Control desde navegador

Puedes controlar el robot directamente desde cualquier navegador:

```
http://192.168.4.1/FO    (Adelante)
http://192.168.4.1/ST    (Parar)
http://192.168.4.1/TR    (Girar derecha)
http://192.168.4.1/VU    (Subir velocidad)
```

## Funciones de motor (públicas)

Si necesitas control más fino, puedes usar directamente:

```cpp
control.motorDelante(1, 0, 1, 0, 180);  // Ambos motores adelante
control.motorAtras(1, 0, 1, 0, 180);    // Ambos motores adelante
```

**Parámetros:** `(IN1, IN2, IN3, IN4, PWM)` donde cada IN puede ser 0 o 1.

## Ejemplo completo con WiFi

```cpp
#include <WiFi.h>
#include <WebServer.h>
#include <JaumeControlManual.h>

const char* ssid = "MiRobot";
const char* password = "12345678";

PCF8575 pcf8575(0x20);
WebServer serverweb(80);
Servo servo1;
JaumeControlManual control(&pcf8575, &serverweb, &servo1);

int dutyCycle = 180;
int velgiro = 180;
int servo_pos_actual = 90;

void setup() {
  Serial.begin(115200);
  Wire.begin(40, 39);
  
  // Configurar PCF8575
  pcf8575.begin();
  for(int i = 0; i < 8; i++) {
    pcf8575.pinMode(i, OUTPUT);
  }
  
  // Configurar PWM
  ledcAttach(ENA, 30000, 8);
  ledcAttach(ENB, 30000, 8);
  ledcAttach(ENC, 30000, 8);
  ledcAttach(END, 30000, 8);
  
  // Configurar librería
  control.configurarPines(P0, P1, P2, P3, P4, P5, P6, P7,
                         41, 42, 2, 1);
  control.configurarServo(4, &servo_pos_actual);
  control.configurarVelocidades(&dutyCycle, &velgiro);
  control.registrarRutasHTTP();
  
  // WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.print("\nIP: ");
  Serial.println(WiFi.localIP());
  
  serverweb.begin();
}

void loop() {
  serverweb.handleClient();
}
```

## Hardware compatible

- **ESP32** (todos los modelos con WiFi)
- **PCF8575** (expansor I2C de 16 bits)
- **Motores DC** con driver (L298N, TB6612, etc.)
- **Servo** compatible con ESP32Servo
- Configuración **4WD** (4 ruedas motrices)

## Pines recomendados

**I2C:**
- SDA: GPIO 40
- SCL: GPIO 39

**PWM Motores:**
- ENA: GPIO 41
- ENB: GPIO 42
- ENC: GPIO 2
- END: GPIO 1

**Servo:**
- Señal: GPIO 4

## Notas importantes

- Las variables de velocidad se pasan por **puntero** para permitir ajuste dinámico
- La función `registrarRutasHTTP()` usa lambdas de C++11
- El servo se mueve suavemente para evitar movimientos bruscos
- Todas las rutas HTTP envían respuesta 200 automáticamente

## Debugging

Para activar mensajes de debug, edita `JaumeControlManual.cpp` y descomenta las líneas:

```cpp
Serial.print("motorDelante: ");
// ... líneas de debug
```

## Autor

Jaime - Profesor de Electrónica  
Febrero 2026

## Licencia

Uso libre para proyectos educativos
