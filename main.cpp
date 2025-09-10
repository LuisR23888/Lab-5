#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display

#define BTN1 15
#define BTN2 4

#define POT1 26
#define POT2 32

#define delayBounce 250


void initBoton(void);
void IRAM_ATTR BTN1_ISR (void);

void initBoton2(void);
void IRAM_ATTR BTN2_ISR (void);

// Variables globales
volatile int32_t contador;

volatile bool btn1Pressed;
volatile uint32_t lastISRBtn1 = 0;

volatile bool btn2Pressed;
volatile uint32_t lastISRBtn2 = 0;

volatile bool bandera;
volatile uint32_t lastTime = 0;

int PT1 = 0;
int PT2 = 0;

float MAP = 0;
float Volt = 0; 


//ISRs - Rutinas de interrupcion
void IRAM_ATTR BTN1_ISR (void){
  uint32_t tiempoActual = millis();

  if(tiempoActual - lastISRBtn1 > delayBounce){
    btn1Pressed = true;
    lastISRBtn1 = tiempoActual;
  }
  
}

void IRAM_ATTR BTN2_ISR (void){
  uint32_t tiempoActual2 = millis();

  if(tiempoActual2 - lastISRBtn2 > delayBounce){
    btn2Pressed = true;
    lastISRBtn2 = tiempoActual2;
  }
  
}

void setup(){

  Serial.begin(115200);
  initBoton();
  initBoton2();
  
  lcd.init();                      // initialize the lcd 
  // Print a message to the LCD.
  lcd.backlight();


  //lcd.print(0);
  //contador=0;

}


void loop(){
  lcd.setCursor(0,0);
  lcd.print("PT1:");

  lcd.setCursor(6,0);
  lcd.print("PT2:");

  lcd.setCursor(11,0);
  lcd.print("CONT:");
  lcd.setCursor(11,1);

  PT1 = analogRead(POT1);
  PT2 = analogRead(POT2);
  MAP=map(PT2, 0, 4095, 0, 3300);
  Volt=MAP/1000;

  uint32_t currentTime = millis();

  if (currentTime - lastTime > 200) { 
    
    lcd.clear(); // Limpia el espacio anterior
    lcd.setCursor(0, 1);
    lcd.print(PT1);

    lcd.setCursor(6, 1);
    lcd.setCursor(6, 1);
    lcd.print(Volt);

    lcd.setCursor(11,1);
    lcd.print(contador);

    lcd.setCursor(11,1);
    lcd.print(contador);


    lastTime = currentTime;
  }
  Serial.println(Volt);

  if (btn1Pressed){
    btn1Pressed=false;
    contador++;
    if(contador>255){
      contador=0;
    } 
    
  }

  if (btn2Pressed){
    btn2Pressed=false;
    contador--;
    if(contador<0){
      contador=255;
    }

  }
}

void initBoton(void){
  pinMode(BTN1, INPUT_PULLUP);
  attachInterrupt(BTN1, &BTN1_ISR, FALLING);

}
  void initBoton2(void){
  pinMode(BTN2, INPUT_PULLUP);
  attachInterrupt(BTN2, &BTN2_ISR, FALLING);

}