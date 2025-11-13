
#include "BluetoothSerial.h"
#include <Arduino.h>
BluetoothSerial SerialBT;

String device_name = "ESP32-Samuroide";

// Check if Bluetooth is available
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

// Check Serial Port Profile
#if !defined(CONFIG_BT_SPP_ENABLED)
#error Serial Port Profile for Bluetooth is not available or not enabled. It is only available for the ESP32 chip.
#endif

//Control de motores
int IN1 = 23;
int IN2 = 25;
int IN3 = 26;
int IN4 = 27;

//Enables
int enA = 17;
int enB = 16;

//Nombre de senal
char btSignal;

void setup() {
  Serial.begin(115200);
  SerialBT.begin(device_name);  //Bluetooth device name
  //SerialBT.deleteAllBondedDevices(); // Uncomment this to delete paired devices; Must be called after begin

//Confugración de pines
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);  

//Inicia apagado
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

}

void loop() {

  while(SerialBT.available()){
    btSignal = SerialBT.read();
    Serial.println(btSignal);
    if (btSignal == 'F'){

      adelante();
    } 
    else if (btSignal == 'B'){

      reversa();
    }

   else if (btSignal == 'R'){

      derecha();
    }

   else if (btSignal == 'L'){

      izquierda();
    }
  } 

}

void adelante(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, HIGH);
  digitalWrite(enA, HIGH);
  digitalWrite(enB, HIGH);

}

void reversa(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH); 
   digitalWrite(enA, HIGH);
  digitalWrite(enB, HIGH);
}

void izquierda(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(enA, HIGH);
  digitalWrite(enB, HIGH);

}

void derecha(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);  
  digitalWrite(enA, HIGH);
  digitalWrite(enB, HIGH);
}