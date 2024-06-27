#include "Arduino.h"
#include "Gauge.h"


/**
 * @brief Constructeur de la classe Gauge avec paramètre.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe Gauge est créé en spécifiant un paramètre gaugepin.
 * Il initialise la variable de classe _gaugepin avec la valeur passée en tant que paramètre lors de la création de l'objet.
 * Cela permet de spécifier le pin du microcontrôleur auquel est connecté le capteur Gauge au moment de la création de l'objet.
 * Vous pouvez ensuite utiliser la fonction Gauge::getgaugepin pour récupérer le pin utilisé par l'objet Gauge.
 *
 * @param gaugepin Le numéro du pin auquel est connecté le capteur Gauge pour cet objet.
 */
Gauge::Gauge(int gaugepin){
  _gaugepin = gaugepin;
}

/**
 * @brief Constructeur par défaut de la classe Gauge.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe Gauge est créé sans spécifier de paramètre.
 * Il initialise la variable de classe _gaugepin avec la valeur du pin A17 par défaut.
 * Cela signifie que si aucun pin n'est spécifié lors de la création de l'objet, le capteur Gauge sera configuré pour utiliser le pin A17 par défaut.
 * Vous pouvez ensuite utiliser les fonctions Gauge::setgaugepin et Gauge::getgaugepin pour modifier ou récupérer le pin utilisé.
 */
Gauge::Gauge(){
  _gaugepin = A17;
}

/**
 * @brief Acquiert les données du capteur Gauge.
 *
 * Cette fonction effectue l'acquisition des données du capteur Gauge à partir du pin analogique _gaugepin.
 * Elle lit la valeur analogique présente sur ce pin et la retourne sous forme d'un entier signé (int16_t).
 *
 * @return La valeur acquise du capteur Gauge en tant qu'entier signé (int16_t).
 */
int16_t Gauge::acquire(){
  int16_t breath = analogRead(_gaugepin);
  //Serial.print("fin gauge   : ");
  //Serial.println(micros());
  return breath;
}

/**
 * @brief Définit le pin utilisé pour le capteur Gauge.
 *
 * Cette fonction est utilisée pour définir le pin du microcontrôleur auquel est connecté le capteur Gauge.
 * Le pin du capteur Gauge est spécifié en tant que paramètre (gaugepin) lors de l'appel de cette fonction.
 * La valeur de gaugepin sera affectée à la variable de classe _gaugepin pour mémoriser le pin utilisé.
 *
 * @param gaugepin Le numéro du pin auquel est connecté le capteur Gauge.
 */
void Gauge::setgaugepin(int gaugepin){
  _gaugepin = gaugepin;
}

/**
 * @brief Obtient le numéro du pin utilisé pour le capteur Gauge.
 *
 * Cette fonction est utilisée pour obtenir le numéro du pin du microcontrôleur auquel est connecté le capteur Gauge.
 * Elle retourne la valeur actuellement stockée dans la variable de classe _gaugepin, qui représente le pin utilisé.
 *
 * @return Le numéro du pin auquel est connecté le capteur Gauge.
 */
int Gauge::getgaugepin(){
  return _gaugepin;
}
