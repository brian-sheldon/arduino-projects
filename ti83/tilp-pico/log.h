
#ifdef ESP32
  const int logSize = 50000;
#else
  const int logSize = 100000;
#endif

char logBuffer[ logSize ];
int logIndex = 1;
//logBuffer[ logIndex++ ] = '\0';

int logZero() {
  int pos = -1;
  for ( int i = 0; i < logSize; i++ ) {
    if ( logBuffer[i] == '\0' ) {
      pos = i;
      break;
    }
  }
  return pos;
}

void addLog( String logEntry ) {
  if ( logIndex + logEntry.length() + 1 < logSize ) {
    logIndex--;
    memcpy( logBuffer + logIndex, logEntry.c_str(), logEntry.length() );
    logIndex += logEntry.length();
    logBuffer[ logIndex++ ] = '\0';
  }
}

void clearLog() {
  logBuffer[ 0 ] = '\0';
  logIndex = 1;
}

//addLog( "" );

