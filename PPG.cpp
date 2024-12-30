#include "Arduino.h"
#include "PPG.h"
#include "DFRobot_MAX30102.h"

extern DFRobot_MAX30102 particleSensor;
/**
 * @brief Constructeur de la classe PPG avec paramètre.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe PPG est créé en spécifiant un paramètre PPGpin.
 * Il initialise la variable de classe _PPGpin avec la valeur passée en tant que paramètre lors de la création de l'objet.
 * Cela permet de spécifier le pin du microcontrôleur auquel est connecté le capteur PPG au moment de la création de l'objet.
 * Vous pouvez ensuite utiliser la fonction PPG::getPPGpin pour récupérer le pin utilisé par l'objet PPG.
 *
 * @param PPGpin Le numéro du pin auquel est connecté le capteur PPG pour cet objet.
 */
PPG::PPG(int PPGpin)
{
  _PPGpin = PPGpin;
}

/**
 * @brief Constructeur de la classe PPG.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe PPG est créé.
 * Il initialise la variable de classe _PPGpin avec la valeur du pin A2 par défaut.
 * Cela signifie que si aucun pin n'est spécifié lors de la création de l'objet, le capteur PPG sera configuré pour utiliser le pin A2 par défaut.
 * Vous pouvez ensuite utiliser les fonctions PPG::setPPGpin et PPG::getPPGpin pour modifier ou récupérer le pin utilisé.
 */
PPG::PPG()
{
  _PPGpin = A2;
}

/**
 * @brief Acquiert les données du capteur PPG (Photopléthysmographie).
 *
 * Cette fonction effectue l'acquisition des données du capteur PPG à partir du pin analogique _PPGpin.
 * Elle lit la valeur analogique présente sur ce pin et la retourne sous forme d'un entier signé (int16_t).
 *
 * @return La valeur acquise du capteur PPG en tant qu'entier signé (int16_t).
 */
int16_t PPG::acquire()
{
  int16_t Signal = analogRead(_PPGpin);
  // int16_t Signal = particleSensor.readLatestSample();
  return Signal;
}

/**
 * @brief Définit le pin utilisé pour le capteur PPG (Photopléthysmographie).
 *
 * Cette fonction est utilisée pour définir le pin du microcontrôleur auquel est connecté le capteur PPG.
 * Le pin du capteur PPG est spécifié en tant que paramètre (PPGpin) lors de l'appel de cette fonction.
 * La valeur de PPGpin sera affectée à la variable de classe _PPGpin pour mémoriser le pin utilisé.
 *
 * @param PPGpin Le numéro du pin auquel est connecté le capteur PPG.
 */
void PPG::setPPGpin(int PPGpin)
{
  _PPGpin = PPGpin;
}

/**
 * @brief Obtient le numéro du pin utilisé pour le capteur PPG (Photopléthysmographie).
 *
 * Cette fonction est utilisée pour obtenir le numéro du pin du microcontrôleur auquel est connecté le capteur PPG.
 * Elle retourne la valeur actuellement stockée dans la variable de classe _PPGpin, qui représente le pin utilisé.
 *
 * @return Le numéro du pin auquel est connecté le capteur PPG.
 */
int PPG::getPPGpin()
{
  return _PPGpin;
}
