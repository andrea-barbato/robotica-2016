int nearFlag = 13;

void setup() {
  // put your setup code here, to run once:
  pinMode(nearFlag, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int temp = 1023;
  int AnTemp = 0;
  int soglia = 470;  //2.3 volt (1023*2.3/5)  
  for(int i=0; i<4; i++){
    AnTemp = analogRead(i);
    if(AnTemp<temp)
      temp=AnTemp;   
  }
  
  if(temp<soglia)
    digitalWrite(nearFlag, HIGH);
  else
    digitalWrite(nearFlag, LOW);
}
