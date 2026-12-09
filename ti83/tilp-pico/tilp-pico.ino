
#define WIFI_ON

#ifdef WIFI_ON

  #include "ws.h"

#endif

const unsigned long TX_TIMEOUT = 50; // ms
const unsigned long RX_TIMEOUT = 5;

#ifdef ESP32
  
  const int TIP = 6;
  const int RING = 7;
  
  const int TIP_LED = 12;
  const int RING_LED = 11;
  
  const int ACTIVE_LED = 13;
  
#else
  
  const int TIP = 17;
  const int RING = 16;
  
  const int TIP_LED = 19;
  const int RING_LED = 18;
  
  const int ACTIVE_LED = 20;

#endif

#include "snd.h"
#include "rcv.h"

const unsigned long ACTIVE_LED_ON_TIME = 20; // ms

void syncTipRing() {
  digitalWrite( TIP_LED, digitalRead( TIP ) );
  digitalWrite( RING_LED, digitalRead( RING ) );
}

volatile int tip_value = LOW;
volatile int ring_value = LOW;

void handleTipChange() {
  tip_value = digitalRead( TIP );
  digitalWrite( TIP_LED, digitalRead( TIP ) );
}

void handleRingChange() {
  ring_value = digitalRead( RING );
  digitalWrite( RING_LED, digitalRead( RING ) );
}

void setup() {
  
  #ifdef ESP32
    Serial.setRxBufferSize( 1024 );
    Serial.setTxBufferSize( 512 );
  #endif

  Serial.begin( 9600 );
  
  delay( 1500 );
  
  //Serial.println( "starting ..." );

  //Serial2.begin( 9600 );
  //Serial2.println( "started ..." );
  
  #ifdef WIFI_ON
    
    ws_setup();

  #endif

  pinMode( ACTIVE_LED, OUTPUT );
  digitalWrite( ACTIVE_LED, HIGH );

  pinMode( TIP, INPUT_PULLUP );
  pinMode( RING, INPUT_PULLUP );
  
  pinMode( TIP_LED, OUTPUT );
  pinMode( RING_LED, OUTPUT );
  
  syncTipRing();
  
  attachInterrupt( digitalPinToInterrupt( TIP ), handleTipChange, CHANGE );
  attachInterrupt( digitalPinToInterrupt( RING ), handleRingChange, CHANGE );
  
  /* for forwarding serial data from a nano to usb serial
  Serial1.setTX( 16 );
  Serial1.setRX( 17 );
  Serial1.begin( 9600 );
  */
  
}

unsigned long activeStart = 0;
bool active = false;
bool rcving = false;
bool snding = false;
unsigned long nonActiveStart = 0;
bool nonActiveTaskDone = false;
char hexString[10];

//
// loop
//
void loop() {
  
  //while ( true ) {
    //Serial.println( String( tip_value ) + " : " + String( ring_value ) );
    //delay( 200 );
  //}

  #ifdef WIFI_ON
    
    ws_loop();

  #endif
  
  //
  // Set to false to test the TI Blink code
  //

  bool tiSerialEnabled = true;
  
  //
  // TI Link Cable send and receive code
  //
  
  if ( tiSerialEnabled ) {
    
    pinMode( TIP, INPUT_PULLUP );
    pinMode( RING, INPUT_PULLUP );

    //
    // Turn activity led off if it has been on a minimum of ACTIVE_LED_ON_TIME
    //
    if ( millis() - activeStart > 20 ) {
      digitalWrite( ACTIVE_LED, 0 );
    }
    
    //
    // Send byte to Calc if available
    //
    int val;
    while ( Serial.available() > 0 ) {
      activeStart = millis();
      digitalWrite( ACTIVE_LED, 1 );
      val = Serial.read();
      sndByte( val );
      if ( ! active ) {
        Serial2.print( "PC: " );

        #ifdef WIFI_ON
          
          addLog( "<div class='pc'>PC: " );

        #endif

      }
      sprintf( hexString, "%02x", val );
      Serial2.print( String( hexString ) + " " );
      
      #ifdef WIFI_ON
        
        addLog( String( hexString ) + " " );

      #endif

      active = true;
      rcving = true;
    }
    if ( active && rcving ) {
      Serial2.println();

      #ifdef WIFI_ON
        
        addLog( "</div>" );
        
      #endif

      active = false;
      rcving = false;
    }
    
    //
    // Receive byte from Calc if available
    //
    uint8_t byteFromCalc;
    if ( rcvByte( byteFromCalc ) ) {
      digitalWrite( ACTIVE_LED, 1 );
      Serial.write( byteFromCalc );
      if ( ! active ) {
        //Serial.print( "TI: " );
        Serial2.print( "TI: " );
        
        #ifdef WIFI_ON
          
          addLog( "<div class='ti'>TI: " );

        #endif

      }
      sprintf( hexString, "%02x", byteFromCalc );
      //Serial.print( String( byteFromCalc, HEX ) + " " );
      Serial2.print( String( hexString ) + " " );

      #ifdef WIFI_ON
        
        addLog( String( hexString ) + " " );

      #endif

      activeStart = millis();
      active = true;
      snding = true;
    }
    if ( active && snding ) {
      if ( millis() - activeStart > 50 ) {
        //Serial.println();
        Serial2.println();

        #ifdef WIFI_ON
          
          addLog( "</div>" );

        #endif

        active = false;
        snding = false;
      }
    }
  
    if ( active ) {
      nonActiveStart = millis();
      nonActiveTaskDone = false;
    } else {
      if ( ! nonActiveTaskDone ) {
        if ( millis() - nonActiveStart > 200 ) {
          
          #ifdef WIFI_ON
            
            addLog( "<br>" );

          #endif

          nonActiveTaskDone = true;
        }
      }
    }
  } // End of TI Cable send and receive code

  /*
  if ( Serial1.available() ) {
    millisActive = millis();
    int val = Serial1.read();
    //Serial.print( String( val, HEX ) + ":" );
    Serial.write( val );
    if ( millis() - millisActive > 50 ) {
        linefeedSent = false;
    }
  }

  if ( millis() - millisActive > 50 ) {
    if ( ! linefeedSent ) {
      //Serial.println();
      linefeedSent = true;
    }
  }
  */

}

