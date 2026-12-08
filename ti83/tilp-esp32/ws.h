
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

String getHTML() {
  String html = "<!DOCTYPE html>";
  html += "<html>";
  html += "  <head>";
  html += "    <style>";
  html += "      .log {";
  html += "        font-family: \"Courier New\", Courier, monospace;";
  html += "        font-weight: bold;";
  html += "      }";
  html += "      .pc {";
  html += "        background-color: #CCFFCC;";
  html += "      }";
  html += "      .ti {";
  html += "        background-color: #FFCCCC;";
  html += "      }";
  html += "    </style>";
  html += "    <script>";
  html += "      function sendCommand( url ) {";
  html += "        fetch( url );";
  html += "      }";
  html += "  </script>";
  html += "  </head>";
  html += "  <body>";
  html += "    <h1>TI-83 Link Cable Log</h1>";
  html += "    <div>";
  html += "      <button onclick=\"sendCommand('/clearLog')\">Clear Log</button>";
  html += "    </div>";
  html += "    <br>";
  html += "    <div class=\"log\">";
  html +=        logBuffer;
  html += "    <br>";
  /*
  char hexString[10];
  for ( int i = 0; i < logIndex; i++ ) {
    sprintf( hexString, "%02x", logBuffer[ i ] );
    html += hexString;
    if ( ( i % 16 ) == 0 ) {
      html += "<br>";
    }
  }
  */
  html += "    <br>Log Index: " + String( logIndex ) + " of " + String( logSize );
  html += "    </div>";
  html += "  </body>";
  html += "</html>";
  return html;
}

void handleRoot() {
  server.send( 200, "text/html", getHTML() );
}

void handleClearLog() {
  clearLog();
  delay( 500 );
  server.send( 200, "text/plain", "OK" );
}

void ws_setup() {

  //WiFi.begin( ssid, passwd );

  WiFi.mode( WIFI_STA );

  wifiMulti.addAP( ssid1, passwd1 );
  wifiMulti.addAP( ssid2, passwd2 );

  while ( wifiMulti.run() != WL_CONNECTED ) {
    delay( 500 );
  }

  server.on( "/", handleRoot );
  server.on( "/clearLog", handleClearLog );

  server.begin();

}

void ws_loop() {
  wifiMulti.run();
  server.handleClient();
}
