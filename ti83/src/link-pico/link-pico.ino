
#include <WiFi.h>
#include <WiFiMulti.h>
#include <WebServer.h>

//
// The auth credentials are kept in a private file that in not pushed to GitHub
//
// A private auth.h needs to be created with the following lines.
// The ssid and passwd must be entered.
//
// const char* ssid = "";
// const char* passwd = "";
//

#include "auth.h"

WiFiMulti wifiMulti;
WebServer server( 80 );

#include "log.h"

#include "ws.h"

const unsigned long TX_TIMEOUT = 50; // ms
const unsigned long RX_TIMEOUT = 5;

const int TIP = 17;
const int RING = 16;

const int TIP_LED = 19;
const int RING_LED = 18;

#include "snd.h"
#include "rcv.h"

const int ACTIVE_LED = 20;
const unsigned long ACTIVE_LED_ON_TIME = 20; // ms

void syncTipRing() {
  digitalWrite( TIP_LED, digitalRead( TIP ) );
  digitalWrite( RING_LED, digitalRead( RING ) );
}

void handleTipChange() {
  digitalWrite( TIP_LED, digitalRead( TIP ) );
}

void handleRingChange() {
  digitalWrite( RING_LED, digitalRead( RING ) );
}

void setup() {

  Serial.begin( 9600 );
  
  Serial2.begin( 9600 );
  Serial2.println( "started ..." );

  ws_setup();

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
void loop() {
  
  ws_loop();
  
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
        addLog( "<div class='pc'>PC: " );
      }
      sprintf( hexString, "%02x", val );
      Serial2.print( String( hexString ) + " " );
      addLog( String( hexString ) + " " );
      active = true;
      rcving = true;
    }
    if ( active && rcving ) {
      Serial2.println();
      addLog( "</div>" );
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
        addLog( "<div class='ti'>TI: " );
      }
      sprintf( hexString, "%02x", byteFromCalc );
      //Serial.print( String( byteFromCalc, HEX ) + " " );
      Serial2.print( String( hexString ) + " " );
      addLog( String( hexString ) + " " );
      activeStart = millis();
      active = true;
      snding = true;
    }
    if ( active && snding ) {
      if ( millis() - activeStart > 50 ) {
        //Serial.println();
        Serial2.println();
        addLog( "</div>" );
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
          addLog( "<br>" );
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

