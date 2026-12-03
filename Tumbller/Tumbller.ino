/*
 * @Description: In User Settings Edit
 * @Author: your name
 * @Date: 2019-09-12 14:51:36
 * @LastEditTime: 2019-10-11 16:39:57
 * @LastEditors: Please set LastEditors
 */
#include <Arduino.h>// Bibliothèque principale Arduino.
#include "PinChangeInt.h"//Gestion interruptions sur changement d'état des broches
#include "Pins.h"//Définition des différentes broches utilisées
#include "mode.h"//Définition des différents modes utilisés
#include "Command.h"//Gestion des commandes
#include "BalanceCar.h"//Gestion des moteurs et de l'équilibrage



unsigned long start_prev_time = 0;
boolean carInitialize_en = true;
bool standup_pending = false; // variable booléenne sur l'état du bouton

void functionMode()//fonction qui permet de sélectionner le comportement du robot
{
  switch (function_mode)
  {
  case IDLE://Mode inactif
    break;
  default://mode par défaut si aucaun mode ne correspond
    break;
  }
}

void setMotionState()//fonction qui permet de sélectioner les vitesses du robot en fonction de son état de déplacement et de son mode
{
  switch (motion_mode)
  {   
  case STANDBY://rester en place
    setting_car_speed = 0;
    setting_turn_speed = 0;
    break;
  case STOP://S'arrêter
    if (millis() - start_prev_time > 1000)//si le nombre de millisecondes passés- la valeur de la variable est supérieur à 1000 alors:
    {
      function_mode = IDLE;
      if (balance_angle_min <= kalmanfilter_angle && kalmanfilter_angle <= balance_angle_max)//vérification de si l'angle est dans la plage autorisée
      {
        motion_mode = STANDBY;
      }
    }
    break;
  case START:
    if (millis() - start_prev_time > 2000)//si le nombre de millisecondes passés- la valeur de la variable est supérieur à 2000 alors:
    {
      if (balance_angle_min <= kalmanfilter_angle && kalmanfilter_angle <= balance_angle_max)//vérification de si l'angle est dans la plage autorisée
      {
        car_speed_integeral = 0;
        setting_car_speed = 0;
        motion_mode = STANDBY;
      }
      else
      {
        motion_mode = STOP;
        carStop();
      }
    }
    break;
  default://mode par défaut si aucaun mode ne correspond
    break;
  }
}

void keyEventHandle()
{
  if (key_value != '\0')//vérification qu'une touche a été 
  {
    key_flag = key_value;//mémorisation de la touche

    switch (key_value)//en fonction de la touche effectue plusieurs actions
    {
    case '1':
      if (millis() - start_prev_time > 500 && kalmanfilter_angle >= balance_angle_min)//
      {
        car_speed_integral = 0;
        setting_car_speed = 0;
        start_prev_time = millis();//mémorisation du temps passé
        standup_pending = true;
      }
      motion_mode = START;
      break;
    default://mode de défaut
      break;
    }
    if (key_flag == key_value)
    {
      key_value = '\0';
    }
  }
}

void setup()
{

  Serial.begin(9600);//initialisation la communication série à 9600 bauds
  keyInit();//initialisation la réception des commandes
  start_prev_time = millis();//enrgistre le temps de démarrage
  carInitialize();//initialisation les moteurs et l'équilibrage
}

void loop()
{
  getKeyValue();//récupères les commandes
  keyEventHandle();//traite les commandes
  setMotionState();//définit les vitesses du robot
  functionMode();//appel de cette fonction
  static unsigned long print_time;// variable qui est initialisé une seule fois
  if (millis() - print_time > 100)//toutes les 100 ms
  {
    print_time = millis();//enregistre le temps
    Serial.println(kalmanfilter.angle);//affichage sur le moniteur série de l'angle du robot
  }
  static unsigned long start_time;// variable qui est initialisé une seule fois
  if (millis() - start_time < 10)//peandant les 10 premières milisecondes le robot est à l'arrêt
  {
    function_mode = IDLE;
    motion_mode = STOP;
    carStop();
  }
  if (standup_pending && (millis() - start_prev_time >= 2000)) // Enter the pendulum, the car balances...
  {
    standup_pending = false;
    start_prev_time = millis();
    motion_mode = START;
  }
}
