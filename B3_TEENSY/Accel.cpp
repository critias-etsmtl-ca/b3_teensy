#include "Arduino.h"
#include "Accel.h"
//#include <Wire.h>
//#include <SPI.h>
//#include <Adafruit_LIS3DH.h>
//#include <Adafruit_Sensor.h>

// Demo for getting individual unified sensor data from the ICM20948
#include <Adafruit_ICM20948.h>
#include <Adafruit_ICM20X.h>

Adafruit_ICM20948 icm;
Adafruit_Sensor *icm_temp, *icm_accel, *icm_gyro, *icm_mag;

// Used for software SPI
//#define LIS3DH_CLK 27
//#define LIS3DH_MISO 39
//#define LIS3DH_MOSI 26
// Used for hardware & software SPI
//#define LIS3DH_CS 37
// software SPI
//Adafruit_LIS3DH lis = Adafruit_LIS3DH(LIS3DH_CS, LIS3DH_MOSI, LIS3DH_MISO, LIS3DH_CLK);

#define ICM_CS 37
// For software-SPI mode we need SCK/MOSI/MISO pins
#define ICM_SCK 27
#define ICM_MISO 39
#define ICM_MOSI 26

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
  /*if (! lis.begin(0x18)) {   // change this to 0x19 for alternative i2c address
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
  zvar = 0;*/
  Serial.println("Adafruit ICM20948 test!");
  //Wire1.setSDA(17);
  //Wire1.setSCL(16);

  //if (!icm.begin_I2C(ICM20948_I2CADDR_DEFAULT,&Wire1,0)) {
     if (!icm.begin_I2C()) {
     //if (!icm.begin_SPI(ICM_CS)) {
  //if (!icm.begin_SPI(ICM_CS, ICM_SCK, ICM_MISO, ICM_MOSI)) {
    Serial.println("Failed to find ICM20948 chip");
    while (1) {
      delay(10);
    }
  }

  Serial.println("ICM20948 Found!");
  icm_temp = icm.getTemperatureSensor();
  icm_temp->printSensorDetails();

  icm_accel = icm.getAccelerometerSensor();
  icm_accel->printSensorDetails();

  icm_gyro = icm.getGyroSensor();
  icm_gyro->printSensorDetails();

  icm_mag = icm.getMagnetometerSensor();
  icm_mag->printSensorDetails();

    temperature=0;

    acceleration_x=0;
    acceleration_y=0;
    acceleration_z=0;

    gyro_x=0;
    gyro_y=0;
    gyro_z=0;

    magnetic_x=0;
    magnetic_y=0;
    magnetic_z=0;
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
  /*lis.read();

  //Serial.print("fin accel   : ");
  //Serial.println(micros());
  
  sensors_event_t event;
  lis.getEvent(&event);

  xvar = event.acceleration.x;
  yvar = event.acceleration.y;
  zvar = event.acceleration.z;*/
  //  /* Get a new normalized sensor event */
  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;
  sensors_event_t mag;
  //icm_temp->getEvent(&temp);
  //icm_accel->getEvent(&accel);
  //icm_gyro->getEvent(&gyro);
  //icm_mag->getEvent(&mag);
  icm.getEvent(&accel, &gyro, &temp, &mag);

  //temperature=temp.temperature;

  acceleration_x = accel.acceleration.x;
  acceleration_y = accel.acceleration.y;
  acceleration_z = accel.acceleration.z;

  /* Display the results (rotation is measured in rad/s) */
  gyro_x = gyro.gyro.x;
  gyro_y = gyro.gyro.y;
  gyro_z = gyro.gyro.z;

  magnetic_x = mag.magnetic.x;
  magnetic_y = mag.magnetic.y;
  magnetic_z = mag.magnetic.z;

  
}
