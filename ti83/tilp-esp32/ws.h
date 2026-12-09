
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

int views = 0;

#include "log.h"
#include "auth.h"
#include "page.h"

WiFiMulti wifiMulti;
WebServer server( 80 );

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
