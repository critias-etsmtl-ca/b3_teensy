#include <Bounce.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include "AudioShield.h"
#include "RawFile.h"


extern RawFile RawFile;


// GUItool: begin automatically generated code
AudioInputI2S i2s2;       //xy=105,63
AudioAnalyzePeak peak1;   //xy=278,108
AudioRecordQueue queue1;  //xy=281,63
AudioPlaySdRaw playRaw1;  //xy=302,157
AudioOutputI2S i2s1;      //xy=470,120
AudioConnection patchCord1(i2s2, 0, queue1, 0);
AudioConnection patchCord2(i2s2, 0, peak1, 0);
AudioConnection patchCord3(playRaw1, 0, i2s1, 0);
AudioConnection patchCord4(playRaw1, 0, i2s1, 1);
AudioControlSGTL5000 sgtl5000_1;  //xy=265,212
// GUItool: end automatically generated code

/**
 * @brief Constructeur de la classe AudioShield.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe AudioShield est créé.
 * Il initialise le port d'entrée audio `_myInput` en tant que microphone (`AUDIO_INPUT_MIC`).
 * Il alloue 6 blocs de mémoire pour les connexions audio (pour permettre la mise en mémoire tampon du son).
 * Il active le module audio `sgtl5000_1`.
 * Il sélectionne le port d'entrée audio `_myInput` pour être utilisé comme source d'entrée.
 * Il règle le gain du microphone à 40 (peut être ajusté selon les besoins).
 * Il règle le volume de sortie à 0.4 (peut être ajusté selon les besoins).
 * Il initialise la queue audio `queue1`.
 * Il affiche "queue 1 begin" sur le moniteur série.
 */
AudioShield::AudioShield() {
  const int _myInput = AUDIO_INPUT_MIC;
  // Audio connections require memory, and the record queue uses this memory to buffer incoming audio.
  AudioMemory(6);
  // Enable the audio shield, select input, and enable output
  sgtl5000_1.enable();
  sgtl5000_1.inputSelect(_myInput);
  sgtl5000_1.micGain(40);
  sgtl5000_1.volume(0.4);

  queue1.begin();

  Serial.println("queue 1 begin");
}

/**
 * @brief Acquiert des données audio de la queue audio.
 *
 * Cette fonction est utilisée pour acquérir des données audio de la queue audio `queue1`.
 * Lorsque la queue a au moins deux blocs de mémoire disponibles (taille d'un échantillon audio),
 * cette fonction copie deux moitiés du buffer audio `queue1.readBuffer()` dans la mémoire tampon `audio_buffer`.
 * Elle supprime ensuite les blocs utilisés de la queue avec `queue1.freeBuffer()`.
 *
 * @return true si les données audio ont été acquises avec succès, false sinon.
 */
bool AudioShield::acquire() {

  if (queue1.available() >= 2) {                                                                 // Quand tous les buffers sont pleins                                                       // MEMOIRE TAMPON
    memcpy(audio_buffer, queue1.readBuffer(), SIZE_HALF_BUFFER_AUDIO);                           // COPIE LA 1ERE MOITIE DE READ BUFFER DANS LA MEMOIRE TAMPON
    queue1.freeBuffer();                                                                         // ON EFFACE CE QUI A ETE LU
    memcpy(audio_buffer + SIZE_HALF_BUFFER_AUDIO, queue1.readBuffer(), SIZE_HALF_BUFFER_AUDIO);  // COPIE LA 2EME MOITIE DE READ BUFFER DANS LA MEMOIRE TAMPON
    queue1.freeBuffer();                                                                         // ON EFFACE CE QUI RESTE

    return true;
  } 
 return false;
}

/**
 * @brief Nettoie la queue audio en écrivant son contenu dans le fichier de sortie.
 *
 * Cette fonction est utilisée pour nettoyer la queue audio `queue1`.
 * Elle écrit le contenu de la queue (s'il y en a) dans le fichier de sortie associé (`RawFile.frec`).
 * Elle utilise `queue1.readBuffer()` pour accéder aux blocs de mémoire et les écrit directement dans le fichier de sortie.
 * Ensuite, elle supprime les blocs utilisés de la queue avec `queue1.freeBuffer()`.
 */
void AudioShield::cleaningBuffer() {
  while (queue1.available() > 0) {
    RawFile.frec.write((byte*)queue1.readBuffer(), SIZE_HALF_BUFFER_AUDIO);
    queue1.freeBuffer();
  }
}

/**
 * @brief Ajuste le niveau du microphone (volume d'entrée audio).
 *
 * Cette fonction est utilisée pour ajuster le niveau du microphone en réglant le volume de sortie.
 * Le niveau du microphone est ajusté en fonction de la valeur `level` fournie en paramètre.
 *
 * @param level Le niveau du microphone (volume d'entrée audio) à régler. Valeur entre 0.0 (muet) et 1.0 (volume maximal).
 */
void AudioShield::adjustMicLevel(float level) {
  sgtl5000_1.volume(level);
}

/**
 * @brief Obtient le nombre de blocs de mémoire disponibles dans la queue audio.
 *
 * Cette fonction est utilisée pour obtenir le nombre de blocs de mémoire disponibles dans la queue audio `queue1`.
 * Elle renvoie le nombre de blocs disponibles dans la queue.
 *
 * @return Le nombre de blocs de mémoire disponibles dans la queue audio.
 */
int AudioShield::getAvailableQueue() {
  return queue1.available();
}
