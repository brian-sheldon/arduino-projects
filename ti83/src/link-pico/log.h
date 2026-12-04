

const int logSize = 100000;
char logBuffer[ logSize ];
int logIndex = 1;
//logBuffer[ logIndex++ ] = '\0';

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

