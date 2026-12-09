
String getHTML() {
  String html = "<!DOCTYPE html>";
  html += "<html>";
  html += "  <head>";
  html += "    <style>";
  html += "      div {";
  html += "        padding: 10px;";
  html += "      }";
  html += "      .log {";
  html += "        font-family: \"Courier New\", Courier, monospace;";
  html += "        font-weight: bold;";
  html += "      }";
  html += "      .pc {";
  html += "        padding: 0;";
  html += "        background-color: #CCFFCC;";
  html += "      }";
  html += "      .ti {";
  html += "        padding: 0;";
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
  html += "    <div>";
  html += "      Log Index: " + String( logIndex ) + " of " + String( logSize );
  html += "      <br>First Null Byte Position: " + String( logZero() );
  html += "      <br><br>Views: " + String( ++views );
  html += "    </div>";
  html += "    <div class=\"log\">";
  html +=        logBuffer;
  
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

  html += "    </div>";
  html += "  </body>";
  html += "</html>";
  return html;
}
