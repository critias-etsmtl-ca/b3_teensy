#include "Arduino.h"
#include "Accel.h"
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_LIS3DH.h>
#include <Adafruit_Sensor.h>

// Used for software SPI
#define LIS3DH_CLK 27
#define LIS3DH_MISO 39
#define LIS3DH_MOSI 26
// Used for hardware & software SPI
#define LIS3DH_CS 37
// software SPI
Adafruit_LIS3DH lis = Adafruit_LIS3DH(LIS3DH_CS, LIS3DH_MOSI, LIS3DH_MISO, LIS3DH_CLK);

/**
 * @brief Constructeur de la classe Accel.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe Accel est créé.
 * Il initialise le capteur d'accélération LIS3DH avec l'adresse I2C 0x18 (peut être 0x19 pour une autre adresse I2C).
 * Si le capteur ne peut pas être démarré, il affiche "Couldnt start" sur le moniteur série.
 * Ensuite, il affiche le taux de données du capteur (la vitesse à laquelle il envoie les mesures) sur le moniteur série.
 * Il initialise les variables xvar, yvar et zvar à zéro.
 */
Accel::Accel(){
  if (! lis.begin(0x18)) {   // change this to 0x19 for alternative i2c address
    Serial.println("Couldnt start");
    while (1) yield();
  }
  // lis.setDataRate(LIS3DH_DATARATE_50_HZ);
  Serial.print("Data rate set to: ");
  switch (lis.getDataRate()) {
    case LIS3DH_DATARATE_1_HZ: Serial.println("1 Hz"); break;
    case LIS3DH_DATARATE_10_HZ: Serial.println("10 Hz"); break;
    case LIS3DH_DATARATE_25_HZ: Serial.println("25 Hz"); break;
    case LIS3DH_DATARATE_50_HZ: Serial.println("50 Hz"); break;
    case LIS3DH_DATARATE_100_HZ: Serial.println("100 Hz"); break;
    case LIS3DH_DATARATE_200_HZ: Serial.println("200 Hz"); break;
    case LIS3DH_DATARATE_400_HZ: Serial.println("400 Hz"); break;

    case LIS3DH_DATARATE_POWERDOWN: Serial.println("Powered Down"); break;
    case LIS3DH_DATARATE_LOWPOWER_5KHZ: Serial.println("5 Khz Low Power"); break;
    case LIS3DH_DATARATE_LOWPOWER_1K6HZ: Serial.println("16 Khz Low Power"); break;
  }

  xvar = 0;
  yvar = 0;
  zvar = 0;
}


/**
 * @brief Acquiert les données d'accélération du capteur LIS3DH.
 *
 * Cette fonction est utilisée pour acquérir les données d'accélération du capteur LIS3DH.
 * Elle utilise la fonction `lis.read()` pour récupérer les mesures d'accélération du capteur.
 * Ensuite, elle obtient l'événement d'accélération à partir du capteur avec `lis.getEvent(&event)`.
 * Elle met à jour les variables xvar, yvar et zvar avec les valeurs d'accélération obtenues de l'événement.
 * 
 * @note Les valeurs d'accélération sont stockées dans les variables xvar, yvar et zvar de la classe Accel.
 */
void Accel::acquire(){
  lis.read();

  //Serial.print("fin accel   : ");
  //Serial.println(micros());
  
  sensors_event_t event;
  lis.getEvent(&event);

  xvar = event.acceleration.x;
  yvar = event.acceleration.y;
  zvar = event.acceleration.z;
}
