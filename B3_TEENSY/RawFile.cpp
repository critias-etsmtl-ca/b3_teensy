#include <SD.h>
#include "AudioShield.h"
#include "RawFile.h"


#define FILE_BASE_NAME "ALL_DATA"

#define SIZE_BUFFER SIZE_BUFFER_AUDIO + 44     // depend on the csvdata size (actually 24) 13 capteurs qui necessite 2 byte = 34 bytes + 1 byte pour le temps = 35

const int chipSelect = BUILTIN_SDCARD;
const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
char fileName1[] = FILE_BASE_NAME "00.raw";

//extern Sensors Sensors;
extern AudioShield AudioMic;

/**
 * @brief Démarre l'enregistrement des données dans un fichier.
 *
 * Cette fonction est appelée pour commencer l'enregistrement des données dans un fichier SD.
 * Le nom du fichier est généré de manière incrémentielle pour éviter les conflits de noms de fichiers existants.
 * Une fois le nom de fichier généré, un fichier est ouvert en mode écriture (FILE_WRITE) pour l'enregistrement des données.
 * Si aucun nom de fichier disponible n'a pu être généré, un message d'erreur est affiché sur le port série.
 */
void RawFile::startRecording() {
  Serial.println("startRecording");

  while (SD.exists(fileName1)) {
    if (fileName1[BASE_NAME_SIZE + 1] != '9') {
      fileName1[BASE_NAME_SIZE + 1]++;
    } else if (fileName1[BASE_NAME_SIZE] != '9') {
      fileName1[BASE_NAME_SIZE + 1] = '0';
      fileName1[BASE_NAME_SIZE]++;
    } else {
      Serial.println(("Can't create file name"));
      return;
    }
  }

  frec = SD.open(fileName1, FILE_WRITE);
}


RawFile::RawFile() {
  record_flag = false;
}

/**
 * @brief Effectue l'acquisition des données du fichier brut (RawFile).
 *
 * Cette fonction est responsable d'acquérir les données des différents capteurs
 * et de les stocker dans la structure csvData.
 *
 * @param currentTime Le temps actuel utilisé pour mettre à jour le champ currentTime de csvData.
 * @return Retourne true si l'acquisition des données audio a réussi, sinon false.
 */
bool RawFile::acquire(int currentTime) {
  if (AudioMic.acquire()) {

    csvData.currentTime = currentTime;
    //csvData.earHB = _SignalPPG.acquire();
    //csvData.heartHB = _SignalECG.acquire();
    //csvData.breath = _Breathing.acquire();
    //csvData.therm = (int16_t)(analogRead(A3) * 2 - 200);
    _Accel.acquire();
    csvData.acceleration_x = _Accel.acceleration_x;
    csvData.acceleration_y = _Accel.acceleration_y;
    csvData.acceleration_z = _Accel.acceleration_z;

    csvData.gyro_x = _Accel.gyro_x;
    csvData.gyro_y = _Accel.gyro_y;
    csvData.gyro_z = _Accel.gyro_z;

    csvData.magnetic_x = _Accel.magnetic_x;
    csvData.magnetic_y = _Accel.magnetic_y;
    csvData.magnetic_z = _Accel.magnetic_z;

    return true;
  }
  return false;
}

/**
 * @brief Enregistre les données dans un fichier et effectue certaines actions périodiques.
 *
 * Cette fonction est responsable d'enregistrer les données dans un fichier SD en appelant la fonction RawFile::acquire
 * pour obtenir les données à enregistrer. Si record_flag est activé, elle enregistre les données dans le fichier.
 * Elle effectue également des actions périodiques en utilisant un compteur statique (tx). Toutes les 20 itérations, les données
 * de la structure csvData sont imprimées sur le port série au format CSV. Ensuite, les données sont envoyées via la communication UART
 * à l'aide de la fonction _ComUART1.mainUART.
 *
 * @param currentTime Le temps actuel utilisé pour l'acquisition des données.
 */
void RawFile::Recording(int currentTime) {

  if (RawFile::acquire(currentTime)) {
    if (record_flag) {
      byte buffer[sizeof(AudioMic.audio_buffer) + sizeof(csvData)];
      byte* ptr = buffer;

      memcpy(ptr, AudioMic.audio_buffer, sizeof(AudioMic.audio_buffer));
      ptr += sizeof(AudioMic.audio_buffer);
      memcpy(ptr, &csvData, sizeof(csvData));
      //Serial.println(sizeof(AudioMic.audio_buffer));

      frec.write(buffer, sizeof(buffer));
    }
    static long int tx = 0;
    char FileBuffer[50];
    // Faire la meme chose pour l'ecriture SD static int tx = 0;
    tx++;
    
    if (tx == 20) {
      sprintf(FileBuffer, "%d,%d,%d,%d,%d,%f,%f,%f,%f,%f,%f,%f,%f,%f",
              csvData.currentTime,
              csvData.earHB,
              csvData.heartHB,
              csvData.breath,
              csvData.therm, 
              csvData.acceleration_x,
              csvData.acceleration_y,
              csvData.acceleration_z,
              csvData.gyro_x,
              csvData.gyro_y,
              csvData.gyro_z,
              csvData.magnetic_x,
              csvData.magnetic_y,
              csvData.magnetic_z);
      Serial.println(FileBuffer);
      tx = 0;
    }
    _ComUART1.mainUART(csvData.earHB, csvData.heartHB / 3, csvData.breath/3 , csvData.therm / 2,
    csvData.acceleration_x * 15, csvData.acceleration_y * 15, csvData.acceleration_z * 15);
    //_ComUART1.mainUART(csvData.earHB, csvData.heartHB / 3, csvData.breath/3 , csvData.therm / 2,
    //csvData.acceleration_x * 15, csvData.acceleration_y * 15, csvData.acceleration_z * 15,
    //csvData.gyro_x * 15, csvData.gyro_y * 15, csvData.gyro_z * 15,
    //csvData.magnetic_x * 15, csvData.magnetic_y * 15, csvData.magnetic_z * 15);
  }
}

/**
 * @brief Poursuit l'enregistrement des données.
 *
 * Cette fonction permet de continuer l'enregistrement des données en activant le drapeau record_flag.
 * Si le drapeau record_flag est actuellement désactivé (false), la fonction l'active (true) pour autoriser
 * l'enregistrement des données dans le fichier SD lors des appels ultérieurs à la fonction RawFile::Recording.
 */
void RawFile::continueRecording() {
  if (record_flag == false) {
    record_flag = true;
  }
}


/**
 * @brief Continue uniquement la diffusion en continu des données.
 *
 * Cette fonction permet de désactiver l'enregistrement des données dans le fichier SD en désactivant le drapeau record_flag.
 * Si le drapeau record_flag est actuellement activé (true), la fonction le désactive (false) pour arrêter l'enregistrement des données
 * dans le fichier SD lors des appels ultérieurs à la fonction RawFile::Recording.
 */
void RawFile::continueJustStreaming() {
  if (record_flag == true) {
    record_flag = false;
  }
}


/**
 * @brief Arrête l'enregistrement des données et effectue des actions de nettoyage.
 *
 * Cette fonction est appelée pour arrêter l'enregistrement des données. Elle effectue les étapes suivantes :
 * - Appelle la fonction AudioMic.cleaningBuffer() pour effectuer des actions de nettoyage liées au tampon audio.
 * - Désactive le drapeau record_flag pour arrêter l'enregistrement des données dans le fichier SD lors des appels ultérieurs à la fonction RawFile::Recording.
 * - Ferme le fichier actuellement ouvert (frec) pour l'enregistrement des données.
 * - Affiche un message sur le port série indiquant que l'enregistrement a été arrêté.
 */
void RawFile::stopRecording() {
  AudioMic.cleaningBuffer();
  record_flag = false;
  frec.close();
  Serial.println("Stop Recording");
}

/**
 * @brief Définit l'état du drapeau d'enregistrement (record_flag).
 *
 * Cette fonction est utilisée pour définir l'état du drapeau d'enregistrement (record_flag).
 * Le drapeau record_flag est utilisé pour contrôler si l'enregistrement des données dans le fichier SD est activé ou désactivé.
 *
 * @param flag La valeur booléenne qui sera assignée au drapeau d'enregistrement (record_flag).
 *             Si flag est true, l'enregistrement des données sera activé. Si flag est false, l'enregistrement sera désactivé.
 */
void RawFile::setRecordFlag(bool flag) {
  record_flag = flag;
}
