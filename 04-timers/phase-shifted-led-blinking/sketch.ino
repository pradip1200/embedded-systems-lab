
void setup() {
  DDRB|=((1U << PB2) | (1U << PB1));
  TCCR1A = 0;
  TCCR1B = 0;
  TCCR1B|=(1U << WGM12);
  TCCR1A |= (1U << COM1B0);
  TCCR1A |= (1U << COM1A0);
  OCR1A = 31249;
  OCR1B = 15624;
  TCCR1B|=(1U << CS12);
  TCNT1 = 0;
}
void loop() {

}
