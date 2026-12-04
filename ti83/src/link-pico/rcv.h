
bool rcvByte( uint8_t& byte ) {
  unsigned long start;
  int res = 0;
  for ( int i = 1; i <=8; i++ ) {
    start = millis();
    while ( digitalRead( TIP ) == HIGH && digitalRead( RING ) == HIGH ) {
      if ( millis() - start > RX_TIMEOUT ) {
        return false;
      }
    }
    int pc;
    int ti;
    bool bit = ( digitalRead( RING ) == LOW );
    res >>= 1;
    if ( bit ) {
      pc = TIP;
      ti = RING;
      res |= 0x80;
    } else {
      pc = RING;
      ti = TIP;
    }
    pinMode( pc, OUTPUT );
    digitalWrite( pc, LOW );
    start = millis();
    while ( digitalRead( ti ) == LOW ) {
      if ( millis() - start > RX_TIMEOUT ) {
        pinMode( pc, INPUT_PULLUP );
        return false;
      }
    }
    pinMode( pc, INPUT_PULLUP );
  }
  byte = res;
  return true;
}

