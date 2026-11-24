/* TEST TEST TEST 
 * @Description: In User Settings Edit
 * @Author: your name
 * @Date: 2019-09-12 14:51:36
 * @LastEditTime: 2019-10-11 16:39:57
 * @LastEditors: Please set LastEditors
 */
#include <Arduino.h>// Bibliothèque principale Arduino.                                  utile 
#include "PinChangeInt.h"//Gestion interruptions sur changement d'état des broches       utile 
#include "Pins.h"//Définition des différentes broches utilisées                          utile 
#include "mode.h"//Définition des différents modes utilisés                              simplification
#include "Command.h"//Gestion des commandes                                              inutile
#include "BalanceCar.h"//Gestion des moteurs et de l'équilibrage                         utile 
#include "Rgb.h"//Gestion des LED RGB                                                    inutile
#include "Ultrasonic.h"//Gestion du capteur ultrason                                     inutile
#include "voltage.h"//Gestion de la mesure de la tension                                 utile 

unsigned long start_prev_time = 0;
boolean carInitialize_en = true;

void functionMode()//fonction qui permet de sélectionner le comportement du robot
{
  switch (function_mode)
  {
  case IDLE://Mode inactif                         utile 
    break;
  case IRREMOTE://mode de commande infrarouge      utile
    break;
  case OBSTACLE://                                 inutile
    obstacleAvoidanceMode();//fonction pour éviter les obstacle
    break;
  case FOLLOW:
    followMode();//première fonction qui permet de suivre
    break;
  case BLUETOOTH://mode de commande Bluetooth      utile
    break;
  case FOLLOW2://                                  utile 
    followMode2();//deuxième fonction qui permet de suivre 
    break;
  default://mode par défaut si aucaun mode ne correspond
    break;
  }
}

void setMotionState()//fonction qui permet de sélectioner les vitesses du robot en fonction de son état de déplacement et de son mode
{
  switch (motion_mode)
  {
  case FORWARD://Déplacement vers l'avant     inutile 
    switch (function_mode)
    {
    case FOLLOW://première variante pour suivre   
      setting_car_speed = 20;//vitesse de recul ou d'avance 
      setting_turn_speed = 0;//vitesse de rotation
      break;
    case FOLLOW2:
      setting_car_speed = 20;
      setting_turn_speed = 0;
      break;
    case BLUETOOTH://                            
      setting_car_speed = 80;
      break;
    case IRREMOTE://                             
      setting_car_speed = 80;
      setting_turn_speed = 0;
      break;
    default:
      setting_car_speed = 40;
      setting_turn_speed = 0;
      break;
    }
    break;
  case BACKWARD://déplacement arrière      inutile 
    switch (function_mode)
    {
    case FOLLOW:
      setting_car_speed = -20;
      setting_turn_speed = 0;
      break;
    case FOLLOW2:
      setting_car_speed = -20;
      setting_turn_speed = 0;
      break;
    case BLUETOOTH://
      setting_car_speed = -80;
      break;
    case IRREMOTE:
      setting_car_speed = -80;
      setting_turn_speed = 0;
      break;
    default:
      setting_car_speed = -40;
      setting_turn_speed = 0;
      break;
    }
    break;
  case TURNLEFT://Tourner à gauche
    switch (function_mode)
    {
    case FOLLOW:
      setting_car_speed = 0;
      setting_turn_speed = 50;
      break;
    case FOLLOW2:
      setting_car_speed = 0;
      setting_turn_speed = 50;
      break;
    case BLUETOOTH:
      setting_turn_speed = 80;
      break;
    case IRREMOTE:
      setting_car_speed = 0;
      setting_turn_speed = 80;
      break;
    default:
      setting_car_speed = 0;
      setting_turn_speed = 50;
      break;
    }
    break;
  case TURNRIGHT://tourner à droite
    switch (function_mode)
    {
    case FOLLOW:
      setting_car_speed = 0;
      setting_turn_speed = -50;
      break;
    case FOLLOW2:
      setting_car_speed = 0;
      setting_turn_speed = -50;
      break;
    case BLUETOOTH:
      setting_turn_speed = -80;
      break;
    case IRREMOTE:
      setting_car_speed = 0;
      setting_turn_speed = -80;
      break;
    default://mode de défaut
      setting_car_speed = 0;
      setting_turn_speed = -50;
      break;
    }
    break;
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
        rgb.lightOff();//éteindre les lumières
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
        rgb.lightOff();//éteindre les LED
      }
      else
      {
        motion_mode = STOP;
        carStop();
        rgb.brightRedColor();//mets les LED à la couleur rouge
      }
    }
    break;
  default://mode par défaut si aucaun mode ne correspond
    break;
  }
}

void keyEventHandle()//inutile
{
  if (key_value != '\0')//vérification qu'une touche a été 
  {
    key_flag = key_value;//mémorisation de la touche

    switch (key_value)//en fonction de la touche effectue plusieurs actions
    {
    case 's':
      rgb.lightOff();//éteindre les LED
      motion_mode = STANDBY;//Robot à l'arrêt
      break;
    case 'f':
      rgb.flashBlueColorFront();//LED avants bleus
      motion_mode = FORWARD;//Avance du robot
      break;
    case 'b':
      rgb.flashBlueColorback();//LED arrières bleus
      motion_mode = BACKWARD;//Le robot recule
      break;
    case 'l':
      rgb.flashBlueColorLeft();//LED gauche bleu
      motion_mode = TURNLEFT;//le robot troune à gauche
      break;
    case 'i':
      rgb.flashBlueColorRight();//LED droite bleu
      motion_mode = TURNRIGHT;//le robot tourne à droite
      break;
    case '1'://active le premier mode suivi
      function_mode = FOLLOW;
      follow_flag = 0;
      follow_prev_time = millis();
      break;
    case '2'://active le mode évitemment des obstacles
      function_mode = OBSTACLE;
      obstacle_avoidance_flag = 0;
      obstacle_avoidance_prev_time = millis();
      break;
    case '3':
    rgb_loop:
      key_value = '\0';//Remplace la touche mémoriser par du vide
      rgb.flag++;//incrémente le numéro du rgb
      if (rgb.flag > 6)//met le maximum à 6
      {
        rgb.flag = 1;//après 6 on revient à 1
      }
      switch (rgb.flag)
      {
      case 0:
        break;
      case 1:
        if (rgb.theaterChaseRainbow(50) && key_value == '3')//fait un chenillard multicouleur avec une pause de 50 milisecondes 
          goto rgb_loop;
        break;
      case 2:
        if (rgb.rainbowCycle(20) && key_value == '3')//fait un dégradé multicouleur avec une pause de 20 milisecondes
          goto rgb_loop;
        break;
      case 3:
        if (rgb.theaterChase(127, 127, 127, 50) && key_value == '3')//fait un chenillard en blanc
          goto rgb_loop;
        break;
      case 4:
        if (rgb.rainbow(20) && key_value == '3')//fait un arc-en-ciel
          goto rgb_loop;
        break;
      case 5:
        if (rgb.whiteOverRainbow(20, 30, 4) && key_value == '3')//fait un arc-en-ciel avec un effet blanc dessus
          goto rgb_loop;
        break;
      case 6:
        if (rgb.rainbowFade2White(3, 50, 50) && key_value == '3')//fait un arc-en-ciel qui transitionne vers le blanc
          goto rgb_loop;
        break;
        break;
      default:
        break;
      }
      break;
    case '4':
      function_mode = IDLE;
      motion_mode = STOP;
      carBack(110);//fait reculer le robot à une vitesse de 110
      delay((kalmanfilter_angle - 30) * (kalmanfilter_angle - 30) / 8);//attends
      carStop();//arrêt moteurs
      start_prev_time = millis();//mémorisation du temps passé
      rgb.brightRedColor();//allume les LED en rouge
      break;
    case '5':
      if (millis() - start_prev_time > 500 && kalmanfilter_angle >= balance_angle_min)//
      {
        start_prev_time = millis();//mémorisation du temps passé
        motion_mode = START;//mode start
      }
      motion_mode = START;
      break;
    case '6':
      rgb.brightness = 50;//règle la luminosité
      rgb.setBrightness(rgb.brightness);//fixe la luminosité à celle réglée précédemment
      rgb.show();//affichage
      break;
    case '7':
      rgb.brightRedColor();
      rgb.brightness -= 25;//diminue la luminosité de 25
      if (rgb.brightness <= 0)//fixe une limite de luminoisté de 0
      {
        rgb.brightness = 0;
      }
      rgb.setBrightness(rgb.brightness);//fixe la luminosité à celle réglée précédemment
      rgb.show();//affichage
      break;
    case '8':
      rgb.brightRedColor();
      rgb.brightness += 25;//augmente la luminosité de 25
      if (rgb.brightness >= 255)//fixe une limite de luminoisté de 255
      {
        rgb.brightness = 255;
      }
      rgb.setBrightness(rgb.brightness);//fixe la luminosité à celle réglée précédemment
      rgb.show();//affichage
      break;
    case '9':
      rgb.brightness = 0;//règle la luminosité
      rgb.setBrightness(rgb.brightness);//fixe la luminosité à celle réglée précédemment
      rgb.show();//affichage
      break;
    case '0':
      function_mode = FOLLOW2;//deuxième variante de suivi
      follow_flag = 0;
      follow_prev_time = millis();//mémorisation du temps passé
      break;
    case '*'://aucune action
      break;
    case '#'://aucune action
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
  ultrasonicInit();//initialisation le capteur à ultrason
  keyInit();//initialisation la réception des commandes
  rgb.initialize();//initialisation les LED rgb
  voltageInit();//initialisation la mesure de tension
  start_prev_time = millis();//enrgistre le temps de démarrage
  carInitialize();//initialisation les moteurs et l'équilibrage
}
void loop()
{
  getKeyValue();//récupères les commandes                inutile
  getBluetoothData();//récupère les données bluetooth    inutile
  keyEventHandle();//traite les commandes                inutile
  getDistance();//mesure la distance
  voltageMeasure();//Mesure de la tension
  setMotionState();//définit les vitesses du robot
  functionMode();//appel de cette fonction
  checkObstacle();//vérification de présence d'obstacle  inutile 
  rgb.blink(100);//clignotement des LED toutes les 100ms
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
  if (millis() - start_time == 2000) // Enter the pendulum, the car balances...
  {
    key_value = '5';
  }
}
