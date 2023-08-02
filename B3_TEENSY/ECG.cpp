#include "Arduino.h"
#include "ECG.h"

/**
 * @brief Constructeur de la classe ECG avec paramètres.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe ECG est créé en spécifiant les paramètres LOp, LOm, SDN et ecgpin.
 * Il configure les broches définies par LOp, LOm et SDN en tant qu'entrées et la broche SDN en tant que sortie.
 * Il initialise les variables de classe _ecgpin, _LOp, _LOm et _SDN avec les valeurs passées en tant que paramètres.
 * Cela permet de spécifier les pins du microcontrôleur auquel sont connectés le capteur ECG et les circuits de détection de leads off (LO).
 * Vous pouvez ensuite utiliser les fonctions ECG::getecgpin, ECG::getLOp, ECG::getLOm et ECG::getSDN pour récupérer les pins utilisés.
 *
 * @param LOp Le numéro du pin pour le circuit de détection de lead off positif.
 * @param LOm Le numéro du pin pour le circuit de détection de lead off négatif.
 * @param SDN Le numéro du pin de contrôle de mise en veille.
 * @param ecgpin Le numéro du pin auquel est connecté le capteur ECG pour cet objet.
 */
ECG::ECG(int LOp, int LOm, int SDN, int ecgpin){
  pinMode(LOp, INPUT);                                  // Setup for leads off detection LO +
  pinMode(LOm, INPUT);                                  // Setup for leads off detection LO -
  pinMode(SDN, OUTPUT);
  digitalWrite(SDN, HIGH);
  _ecgpin = ecgpin;
  _LOp = LOp;
  _LOm = LOm;
  _SDN = SDN;
}

/**
 * @brief Constructeur par défaut de la classe ECG.
 *
 * Ce constructeur est appelé lorsqu'un objet de la classe ECG est créé sans spécifier de paramètre.
 * Il configure les broches par défaut (_LOp = 25, _LOm = 24, _SDN = 30) en tant qu'entrées et la broche _SDN en tant que sortie.
 * Il initialise la variable de classe _ecgpin avec la valeur du pin A16 par défaut.
 * Cela signifie que si aucun paramètre n'est spécifié lors de la création de l'objet, le capteur ECG sera configuré pour utiliser les pins par défaut.
 * Vous pouvez ensuite utiliser les fonctions ECG::setecgpin, ECG::setLOp, ECG::setLOm, ECG::setSDN, ECG::getecgpin, ECG::getLOp, ECG::getLOm et ECG::getSDN pour modifier ou récupérer les pins utilisés.
 */
ECG::ECG(){
  _ecgpin = A16;
  _LOp = 25;
  _LOm = 24;
  _SDN = 30;
  pinMode(_LOp, INPUT);                                  // Setup for leads off detection LO +
  pinMode(_LOm, INPUT);                                  // Setup for leads off detection LO -
  pinMode(_SDN, OUTPUT);
  digitalWrite(_SDN, HIGH);
}

/**
 * @brief Acquiert les données du capteur ECG.
 *
 * Cette fonction effectue l'acquisition des données du capteur ECG à partir du pin analogique _ecgpin.
 * Avant d'acquérir les données, elle vérifie si les circuits de détection de lead off (LO) sont actifs (LOp ou LOm en état haut).
 * Si l'une des détections de lead off est active, elle retourne 0 (0V) pour indiquer une erreur de signal ECG.
 * Sinon, elle lit la valeur analogique présente sur le pin _ecgpin et la retourne sous forme d'un entier signé (int16_t).
 *
 * @return La valeur acquise du capteur ECG en tant qu'entier signé (int16_t). Si une détection de lead off est active, retourne 0.
 */
int16_t ECG::acquire(){
  int16_t beatvalue=0;
  if((digitalRead(_LOp) == 1)||(digitalRead(_LOm) == 1)){ 
    //Serial.println("ECG error");
  }
  else{
    beatvalue = analogRead(_ecgpin);
    //Serial.print("fin ECG     : ");
    //Serial.println(micros());
  }
  return beatvalue;
}

/**
 * @brief Définit le pin utilisé pour le capteur ECG.
 *
 * Cette fonction est utilisée pour définir le pin du microcontrôleur auquel est connecté le capteur ECG.
 * Le pin du capteur ECG est spécifié en tant que paramètre (ecgpin) lors de l'appel de cette fonction.
 * La valeur de ecgpin sera affectée à la variable de classe _ecgpin pour mémoriser le pin utilisé.
 *
 * @param ecgpin Le numéro du pin auquel est connecté le capteur ECG.
 */
void ECG::setecgpin(int ecgpin){
  _ecgpin = ecgpin;
}

/**
 * @brief Définit le pin pour la détection de lead off positif (LO+).
 *
 * Cette fonction est utilisée pour définir le pin du microcontrôleur auquel est connecté le circuit de détection de lead off positif (LO+).
 * Le pin du circuit de détection LO+ est spécifié en tant que paramètre (LOp) lors de l'appel de cette fonction.
 * La valeur de LOp sera affectée à la variable de classe _LOp pour mémoriser le pin utilisé pour la détection LO+.
 *
 * @param LOp Le numéro du pin auquel est connecté le circuit de détection de lead off positif (LO+).
 */
void ECG::setLOp(int LOp){
  _LOp = LOp;
}

/**
 * @brief Définit le pin pour la détection de lead off négatif (LO-).
 *
 * Cette fonction est utilisée pour définir le pin du microcontrôleur auquel est connecté le circuit de détection de lead off négatif (LO-).
 * Le pin du circuit de détection LO- est spécifié en tant que paramètre (LOm) lors de l'appel de cette fonction.
 * La valeur de LOm sera affectée à la variable de classe _LOm pour mémoriser le pin utilisé pour la détection LO-.
 *
 * @param LOm Le numéro du pin auquel est connecté le circuit de détection de lead off négatif (LO-).
 */
void ECG::setLOm(int LOm){
  _LOm = LOm;
}

/**
 * @brief Définit le pin pour le contrôle de mise en veille (SDN).
 *
 * Cette fonction est utilisée pour définir le pin du microcontrôleur auquel est connecté le contrôle de mise en veille (SDN).
 * Le pin de contrôle SDN est spécifié en tant que paramètre (SDN) lors de l'appel de cette fonction.
 * La valeur de SDN sera affectée à la variable de classe _SDN pour mémoriser le pin utilisé pour le contrôle SDN.
 *
 * @param SDN Le numéro du pin auquel est connecté le contrôle de mise en veille (SDN).
 */
void ECG::setSDN(int SDN){
  _SDN = SDN;
}

/**
 * @brief Obtient le numéro du pin utilisé pour le capteur ECG.
 *
 * Cette fonction est utilisée pour obtenir le numéro du pin du microcontrôleur auquel est connecté le capteur ECG.
 * Elle retourne la valeur actuellement stockée dans la variable de classe _ecgpin, qui représente le pin utilisé.
 *
 * @return Le numéro du pin auquel est connecté le capteur ECG.
 */
int ECG::getecgpin(){
  return _ecgpin;
}

/**
 * @brief Obtient le numéro du pin utilisé pour la détection de lead off positif (LO+).
 *
 * Cette fonction est utilisée pour obtenir le numéro du pin du microcontrôleur auquel est connecté le circuit de détection LO+.
 * Elle retourne la valeur actuellement stockée dans la variable de classe _LOp, qui représente le pin utilisé pour la détection LO+.
 *
 * @return Le numéro du pin auquel est connecté le circuit de détection de lead off positif (LO+).
 */
int ECG::getLOp(){
  return _LOp;
}

/**
 * @brief Obtient le numéro du pin utilisé pour la détection de lead off négatif (LO-).
 *
 * Cette fonction est utilisée pour obtenir le numéro du pin du microcontrôleur auquel est connecté le circuit de détection LO-.
 * Elle retourne la valeur actuellement stockée dans la variable de classe _LOm, qui représente le pin utilisé pour la détection LO-.
 *
 * @return Le numéro du pin auquel est connecté le circuit de détection de lead off négatif (LO-).
 */
int ECG::getLOm(){
  return _LOm;
}

/**
 * @brief Obtient le numéro du pin utilisé pour le contrôle de mise en veille (SDN).
 *
 * Cette fonction est utilisée pour obtenir le numéro du pin du microcontrôleur auquel est connecté le contrôle de mise en veille (SDN).
 * Elle retourne la valeur actuellement stockée dans la variable de classe _SDN, qui représente le pin utilisé pour le contrôle SDN.
 *
 * @return Le numéro du pin auquel est connecté le contrôle de mise en veille (SDN).
 */
int ECG::getSDN(){
  return _SDN;
}
