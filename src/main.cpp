#include <Arduino.h>
#include <string.h>

String input;
char delimiter[] = " ";
char *portion1;
char *portion2;
char *portion3;
char *portion4;
const char* colors[] = {"RED", "GREEN", "YELLOW", "BLUE", "WHITE"};
uint8_t spec_pin;
const uint8_t redled = 2;
const uint8_t greenled = 4;
const uint8_t yellowled = 6;
const uint8_t blueled = 8;
const uint8_t whiteled = 10;
bool status[5] = {false, false, false, false, false};


uint8_t color_finder(char* colour);
uint8_t status_assign(char* stat);
bool isColorValid(char* token);

void setup() {
  Serial.begin(115200);
  while(!Serial){
    ;
  }
  pinMode(redled, OUTPUT);
  pinMode(greenled, OUTPUT);
  pinMode(yellowled, OUTPUT);
  pinMode(blueled, OUTPUT);
  pinMode(whiteled, OUTPUT);
}

void loop() {
  Serial.println("Enter command (All letters must be uppercase, format as given below): ");
  Serial.println("For LED control: {Color} + LED + ON/OFF.");
  Serial.println("For LED blinking: BLINK + {Color} + {Interval between blinks} + {Number of blinks}.");
  Serial.println("For status of LEDs: STATUS.");
  while(Serial.available() == 0){}
  input = Serial.readString();
  input.trim();

  char buffer[64];
  input.toCharArray(buffer, sizeof(buffer));

  portion1 = strtok(buffer, delimiter); //checking if it's COLOR, BLINK or STATUS
  portion2 = strtok(NULL, delimiter); //If color then checking for the word LED , if BLINK then checking color
  portion3 = strtok(NULL, delimiter); //If color checking ON/OFF, if BLINK then checking intervals.
  portion4 = strtok(NULL, delimiter); // No. of blinks.
  
  if(portion1 != NULL && isColorValid(portion1) && strcmp(portion2, "LED") == 0){
    spec_pin = color_finder(portion1);
    uint8_t stat = status_assign(portion1);
    if(spec_pin != 255 && stat != 155){
    if(strcmp(portion3, "ON") == 0){
      if(status[stat] == true){
        Serial.println("It's already on!");
      }
      else{
        digitalWrite(spec_pin, HIGH);
        status[stat] = true;
      }
    }
    else if(strcmp(portion3, "OFF") == 0){
      if(status[stat] == false){
        Serial.println("It's already off!");
      }
      else{
        digitalWrite(spec_pin, LOW);
        status[stat] = false;
      }
    }
  }
  spec_pin = 0;
}
else if(portion1 != NULL && strcmp(portion1, "BLINK") == 0 && isColorValid(portion2)){
  spec_pin = color_finder(portion2);
  int interval = atoi(portion3);
  uint8_t times = atoi(portion4);
  for(int i = 0; i < times; i++){
    digitalWrite(spec_pin, HIGH);
    delay(interval);
    digitalWrite(spec_pin, LOW);
    delay(interval);
  }
  spec_pin = 0;
}
else if(portion1 != NULL && strcmp(portion1, "STATUS") == 0){
  Serial.print("RED LED: ");
  Serial.println(status[0]);
  Serial.print("GREEN LED: ");
  Serial.println(status[1]);
  Serial.print("YELLOW LED: ");
  Serial.println(status[2]);
  Serial.print("BLUE LED: ");
  Serial.println(status[3]);
  Serial.print("WHITE LED: ");
  Serial.println(status[4]);
}
else{
  Serial.println("Invalid Command.");
}
}

uint8_t color_finder(char* colour){
    if(strcmp(colour, "RED") == 0){    
      return redled;
    }
    if(strcmp(colour, "GREEN") == 0){  
      return greenled;
    }
    if(strcmp(colour, "YELLOW") == 0){ 
      return yellowled;
    }
    if(strcmp(colour, "BLUE") == 0){
      return blueled;
    }
    if(strcmp(colour, "WHITE") == 0){
      return whiteled;
    }
    else{
      return 255;  // 255 = invalid colour signal
    }
}

uint8_t status_assign(char* stat){
  if(strcmp(stat, "RED") == 0){    
      return 0;
    }
  if(strcmp(stat, "GREEN") == 0){    
      return 1;
    }
  if(strcmp(stat, "YELLOW") == 0){    
      return 2;
    }
  if(strcmp(stat, "BLUE") == 0){    
      return 3;
    }
  if(strcmp(stat, "WHITE") == 0){    
      return 4;
    }  
  else{
    return 155;
  }
}

bool isColorValid(char* token){
    const char* colors[] = {"RED", "GREEN", "YELLOW", "BLUE", "WHITE"};
    for(int i = 0; i < 5; i++){
        if(strcmp(token, colors[i]) == 0){
           return true;
        }
    }
    return false;
}