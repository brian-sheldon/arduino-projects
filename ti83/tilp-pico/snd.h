
void sndByte(  uint8_t byte ) {
  unsigned long start;

  for ( int i = 1; i <= 8; i++ ){
    bool bit = byte & 0x01;
    byte >>= 1;
    start = millis();
    while ( digitalRead( TIP ) == LOW || digitalRead( RING ) == LOW ) {
      if ( millis() - start > TX_TIMEOUT ) {
        return;
      }
    }
    int pc;
    int ti;
    if ( bit ) {
      pc = RING;
      ti = TIP;
    } else {
      pc = TIP;
      ti = RING;
    }
    pinMode( pc, OUTPUT );
    digitalWrite( pc, LOW );
    start = millis();
    while ( digitalRead( ti ) == HIGH ) {
      if ( millis() - start > TX_TIMEOUT ) {
        pinMode( pc, INPUT_PULLUP );
        return;
      }
    }
    pinMode( pc, INPUT_PULLUP );
    start = millis();
    while ( digitalRead( ti ) == LOW ) {
      if ( millis() - start > TX_TIMEOUT ) {
        return;
      }
    }
  }
}

