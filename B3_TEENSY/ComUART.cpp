#include "Arduino.h"
#include "ComUART.h"


/**
 * @brief Constructeur par défaut de la classe ComUART.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe ComUART est créé.
 * Il initialise la communication UART avec le taux de bauds de 115200 pour le port Serial8.
 * De plus, il initialise la variable i à 0 (non utilisée ailleurs dans le code).
 * Cela permet d'établir la communication série et de préparer le compteur i pour une utilisation ultérieure dans la fonction mainUART.
 */
ComUART::ComUART(){
  Serial8.begin(115200);
  int i = 0;
}

/**
 * @brief Fonction principale pour envoyer les données via la communication UART.
 *
 * Cette fonction est utilisée pour envoyer les données des capteurs via la communication UART.
 * Elle appelle la fonction buffering5ms pour préparer les données dans les tampons (buffers) Val1, Val2, ..., Val7.
 * Lorsque le compteur i atteint 4 (remarque : le compteur i est défini dans le constructeur par défaut, mais il n'est pas utilisé ailleurs dans le code),
 * elle appelle la fonction sendingData pour envoyer les données préparées dans le buffer buff à travers la communication UART.
 *
 * @param PPG Valeur du capteur PPG à envoyer.
 * @param ECG Valeur du capteur ECG à envoyer.
 * @param Jauge Valeur du capteur de jauge à envoyer.
 * @param accelx Valeur du capteur d'accélération selon l'axe X à envoyer.
 * @param accely Valeur du capteur d'accélération selon l'axe Y à envoyer.
 * @param accelz Valeur du capteur d'accélération selon l'axe Z à envoyer.
 * @param thermistance Valeur du capteur thermistance à envoyer.
 */
void ComUART::mainUART(int16_t PPG, int16_t ECG, int16_t Jauge, int16_t accelx,int16_t accely,int16_t accelz,int16_t thermistance){
  buffering5ms(PPG, ECG, Jauge, accelx,accely,accelz, thermistance);
  if (i == 4)
  {
    sendingData();
    i = 0;
  }
}


/**
 * @brief Prépare les données des capteurs dans les tampons (buffers) Val1, Val2, ..., Val7.
 *
 * Cette fonction est utilisée pour préparer les données des capteurs dans les tampons (buffers) Val1, Val2, ..., Val7.
 * Elle prend les valeurs des capteurs (CPT1, CPT2, ..., CPT7) et les répartit en octets dans les tampons correspondants (Val1, Val2, ..., Val7).
 * Remarque : Les tampons Val1, Val2, ..., Val7 sont des tableaux de 4 octets chacun (int16_t est généralement sur 2 octets).
 * Le compteur i est utilisé pour sélectionner les emplacements corrects dans les tampons.
 *
 * @param CPT1 Valeur du capteur 1 à préparer.
 * @param CPT2 Valeur du capteur 2 à préparer.
 * @param CPT3 Valeur du capteur 3 à préparer.
 * @param CPT4 Valeur du capteur 4 à préparer.
 * @param CPT5 Valeur du capteur 5 à préparer.
 * @param CPT6 Valeur du capteur 6 à préparer.
 * @param CPT7 Valeur du capteur 7 à préparer.
 */
void ComUART::buffering5ms(int16_t CPT1, int16_t CPT2, int16_t CPT3, int16_t CPT4, int16_t CPT5, int16_t CPT6, int16_t CPT7) // Autant de variable que de valeurs de capteurs
{
  // ------------Mis en forme de la donnée 16 bits en 2 fois 8-----------------
  
  Val1[0+i] = CPT1 >> 8;
  Val1[1+i] = CPT1 & 0x00FF;

  Val2[0+i] = CPT2 >> 8;
  Val2[1+i] = CPT2 & 0x00FF;

  Val3[0+i] = CPT3 >> 8;
  Val3[1+i] = CPT3 & 0x00FF;

  Val4[0+i] = CPT4 >> 8;
  Val4[1+i] = CPT4 & 0x00FF;

  Val5[0+i] = CPT5>>8;
  Val5[1+i] = CPT5 & 0x00FF;

  Val6[0+i] = CPT6>>8;
  Val6[1+i] = CPT6 & 0x00FF;

  Val7[0+i] = CPT7>>8;
  Val7[1+i] = CPT7 & 0x00FF;

  i += 2;
  // Ajouter des lignes si plus de capteurs
}


/**
 * @brief Envoie les données des capteurs via la communication UART.
 *
 * Cette fonction est utilisée pour envoyer les données des capteurs via la communication UART.
 * Elle copie les octets des tampons Val1, Val2, ..., Val7 dans le buffer buff pour former une trame de données complète.
 * Le buffer buff contient les données préparées par la fonction buffering5ms.
 * Les octets des tampons Val1, Val2, ..., Val7 sont copiés séquentiellement dans le buffer buff pour former la trame de données.
 * Ensuite, elle envoie le buffer buff via la communication UART en utilisant la fonction Serial8.write.
 *
 * @note La taille totale de la trame envoyée est de 28 octets (7 capteurs x 4 octets chacun).
 */
void ComUART::sendingData()
{
  // ----------------------------------------------
  buff[0] = Val1[0];
  buff[1] = Val1[1];
  
  buff[2] = Val2[0];
  buff[3] = Val2[1];
  
  buff[4] = Val3[0];
  buff[5] = Val3[1];
  
  buff[6] = Val4[0];
  buff[7] = Val4[1];
  
  buff[8] = Val5[0];
  buff[9] = Val5[1];
  
  buff[10] = Val6[0];
  buff[11] = Val6[1];

  buff[12] = Val7[0];
  buff[13] = Val7[1];
  
  buff[14] = Val1[2];
  buff[15] = Val1[3];
  
  buff[16] = Val2[2];
  buff[17] = Val2[3];
  
  buff[18] = Val3[2];
  buff[19] = Val3[3];
  
  buff[20] = Val4[2];
  buff[21] = Val4[3];
  
  buff[22] = Val5[2];
  buff[23] = Val5[3];
  
  buff[24] = Val6[2];
  buff[25] = Val6[3];
  
  buff[26] = Val7[2];
  buff[27] = Val7[3];
  // ----------------------------------------------
  Serial8.write(buff, 28);
}
