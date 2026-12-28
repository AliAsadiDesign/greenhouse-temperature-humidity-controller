/*******************************************************
This program was created by the
CodeWizardAVR V3.12 Advanced
Automatic Program Generator
© Copyright 1998-2014 Pavel Haiduc, HP InfoTech s.r.l.
http://www.hpinfotech.com

Project : temperature sensor
Version : 1
Date    : 2019-05-23
Author  : Ali Asadi
Company : Diode
Comments: 


Chip type               : ATmega8
Program type            : Application
AVR Core Clock frequency: 8.000000 MHz
Memory model            : Small
External RAM size       : 0
Data Stack size         : 256
*******************************************************/

#include <mega8.h>
#include <delay.h>

// Declare your global variables here
    int timer1=0;
    int timer0=0;
    int state=0;
    unsigned int tcnt[43];
    int interr=0;
    eeprom int High_temperature_EEPROM;
    eeprom int Low_temperature_EEPROM;
    eeprom int High_humidity_EEPROM;
    eeprom int Low_humidity_EEPROM;
    eeprom int Correction_H_EEPROM;
    eeprom int Correction_T_EEPROM;
    bit finish=1;
    bit calculate=0;
    char a[16]={0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F};
    
    void shiftregister(char in);
    char bin2seg(char in);
    unsigned long int decode(unsigned int time[43]);
    
// External Interrupt 0 service routine
interrupt [EXT_INT0] void ext_int0_isr(void)
{
// Place your code here
    tcnt[interr]=TCNT1;
    interr++;
    if(interr==43){    //receiving data finish
        DDRD|=0x04;    //PORTD.2 is output
        PORTD.2=1;
        GICR&=0xBF;    //turn off interrupt0
        timer1=0;
        calculate=1;
    }
}

// Timer 0 overflow interrupt service routine
interrupt [TIM0_OVF] void timer0_ovf_isr(void)
{
// Place your code here
    timer0++;
    if(timer0==305){
        timer0=0;
        switch(state){
            case 0: state=1;
            break;
            case 1: state=0;
            break;
            default: state=0;
        }    
    }
}

// Timer1 overflow interrupt service routine
interrupt [TIM1_OVF] void timer1_ovf_isr(void)
{
// Place your code here
    timer1++;
}

void main(void)
{
// Declare your local variables here
    
    bit s1=0;
    unsigned long int temp_humi=0;
    int temperature=0;
    int humidity=0;   
    int temperature_with_sign=0;
    bit sensor_connection=1;
    bit first_Er=0;
    bit temperature_sign=0;
    bit sign_display=0;
    int old_display=0;
    int new_display=0;
    int High_temperature;
    int Low_temperature;
    int High_humidity;
    int Low_humidity;
    int Correction_H;
    int Correction_T;
    bit relay1=0;
    bit relay2=0;
    bit relay=0;
    
// Input/Output Ports initialization
// Port B initialization
// Function: Bit7=Out Bit6=In Bit5=In Bit4=Out Bit3=Out Bit2=Out Bit1=Out Bit0=Out 
DDRB=(1<<DDB7) | (0<<DDB6) | (0<<DDB5) | (1<<DDB4) | (1<<DDB3) | (1<<DDB2) | (1<<DDB1) | (1<<DDB0);
// State: Bit7=0 Bit6=T Bit5=T Bit4=0 Bit3=0 Bit2=0 Bit1=0 Bit0=0 
PORTB=(0<<PORTB7) | (0<<PORTB6) | (0<<PORTB5) | (0<<PORTB4) | (0<<PORTB3) | (0<<PORTB2) | (0<<PORTB1) | (0<<PORTB0);

// Port C initialization
// Function: Bit6=In Bit5=In Bit4=In Bit3=In Bit2=In Bit1=In Bit0=In 
DDRC=(0<<DDC6) | (0<<DDC5) | (0<<DDC4) | (0<<DDC3) | (0<<DDC2) | (0<<DDC1) | (0<<DDC0);
// State: Bit6=T Bit5=T Bit4=P Bit3=P Bit2=P Bit1=P Bit0=P 
PORTC=(0<<PORTC6) | (0<<PORTC5) | (1<<PORTC4) | (1<<PORTC3) | (1<<PORTC2) | (1<<PORTC1) | (1<<PORTC0);

// Port D initialization
// Function: Bit7=In Bit6=Out Bit5=Out Bit4=Out Bit3=Out Bit2=Out Bit1=Out Bit0=In 
DDRD=(1<<DDD7) | (1<<DDD6) | (1<<DDD5) | (1<<DDD4) | (1<<DDD3) | (1<<DDD2) | (1<<DDD1) | (0<<DDD0);
// State: Bit7=T Bit6=1 Bit5=0 Bit4=1 Bit3=1 Bit2=1 Bit1=1 Bit0=T 
PORTD=(0<<PORTD7) | (1<<PORTD6) | (0<<PORTD5) | (1<<PORTD4) | (1<<PORTD3) | (1<<PORTD2) | (1<<PORTD1) | (0<<PORTD0);

// Timer/Counter 0 initialization
// Clock source: System Clock
// Clock value: 7.813 kHz
TCCR0=(1<<CS02) | (0<<CS01) | (1<<CS00);
TCNT0=0x00;

// Timer/Counter 1 initialization
// Clock source: System Clock
// Clock value: 1000.000 kHz
// Mode: Normal top=0xFFFF
// OC1A output: Disconnected
// OC1B output: Disconnected
// Noise Canceler: Off
// Input Capture on Falling Edge
// Timer Period: 65.536 ms
// Timer1 Overflow Interrupt: On
// Input Capture Interrupt: Off
// Compare A Match Interrupt: Off
// Compare B Match Interrupt: Off
TCCR1A=(0<<COM1A1) | (0<<COM1A0) | (0<<COM1B1) | (0<<COM1B0) | (0<<WGM11) | (0<<WGM10);
TCCR1B=(0<<ICNC1) | (0<<ICES1) | (0<<WGM13) | (0<<WGM12) | (0<<CS12) | (1<<CS11) | (0<<CS10);
TCNT1H=0x00;
TCNT1L=0x00;
ICR1H=0x00;
ICR1L=0x00;
OCR1AH=0x00;
OCR1AL=0x00;
OCR1BH=0x00;
OCR1BL=0x00;

// Timer/Counter 2 initialization
// Clock source: System Clock
// Clock value: Timer2 Stopped
// Mode: Normal top=0xFF
// OC2 output: Disconnected
ASSR=0<<AS2;
TCCR2=(0<<PWM2) | (0<<COM21) | (0<<COM20) | (0<<CTC2) | (0<<CS22) | (0<<CS21) | (0<<CS20);
TCNT2=0x00;
OCR2=0x00;

// Timer(s)/Counter(s) Interrupt(s) initialization
TIMSK=(0<<OCIE2) | (0<<TOIE2) | (0<<TICIE1) | (0<<OCIE1A) | (0<<OCIE1B) | (1<<TOIE1) | (1<<TOIE0);

// External Interrupt(s) initialization
// INT0: On
// INT0 Mode: Falling Edge
// INT1: Off
GICR|=(0<<INT1) | (1<<INT0);
MCUCR=(0<<ISC11) | (0<<ISC10) | (1<<ISC01) | (0<<ISC00);
GIFR=(0<<INTF1) | (1<<INTF0);

// USART initialization
// USART disabled
UCSRB=(0<<RXCIE) | (0<<TXCIE) | (0<<UDRIE) | (0<<RXEN) | (0<<TXEN) | (0<<UCSZ2) | (0<<RXB8) | (0<<TXB8);

// Analog Comparator initialization
// Analog Comparator: Off
// The Analog Comparator's positive input is
// connected to the AIN0 pin
// The Analog Comparator's negative input is
// connected to the AIN1 pin
ACSR=(1<<ACD) | (0<<ACBG) | (0<<ACO) | (0<<ACI) | (0<<ACIE) | (0<<ACIC) | (0<<ACIS1) | (0<<ACIS0);
SFIOR=(0<<ACME);

// ADC initialization
// ADC disabled
ADCSRA=(0<<ADEN) | (0<<ADSC) | (0<<ADFR) | (0<<ADIF) | (0<<ADIE) | (0<<ADPS2) | (0<<ADPS1) | (0<<ADPS0);

// SPI initialization
// SPI disabled
SPCR=(0<<SPIE) | (0<<SPE) | (0<<DORD) | (0<<MSTR) | (0<<CPOL) | (0<<CPHA) | (0<<SPR1) | (0<<SPR0);

// TWI initialization
// TWI disabled
TWCR=(0<<TWEA) | (0<<TWSTA) | (0<<TWSTO) | (0<<TWEN) | (0<<TWIE);

// Global enable interrupts
#asm("sei")

PORTD.3=1;    //Cut off the first relay
PORTD.4=1;    //Cut off the second relay
High_temperature=High_temperature_EEPROM;delay_ms(10);
Low_temperature=Low_temperature_EEPROM;delay_ms(10);
High_humidity=High_humidity_EEPROM;delay_ms(10);
Low_humidity=Low_humidity_EEPROM;delay_ms(10);
Correction_H=Correction_H_EEPROM;delay_ms(10);
Correction_T=Correction_T_EEPROM;delay_ms(10);


shiftregister(bin2seg(a[0]));
shiftregister(bin2seg(a[0]));
PORTD.2=1;
timer1=0;
while(timer1<32){}
//First send request to the sensor
    PORTD.2=0;
    TCNT1=0;
    while(TCNT1<1000){}
    PORTD.2=1;
    timer1=0;
    timer0=0;
///////////////////////////////////

while (1)
      {
      // Place your code here
        //Send the request to the sensor every two seconds
        if(timer1>16 && finish==1){
            PORTD.2=0;
            finish=0;
            s1=1;
            timer1=0;
            TCNT1=0;
        }
        
        if(TCNT1>1000 && s1==1){
            s1=0;
            PORTD.2=1;
            DDRD&=0xFB;    //PORTD.2 is input  
            interr=0;
            TCNT1=0;
            GICR|=0x4F;    //turn on interrupt0    
        }
        ///////////////////////////////////////////// 
        //If the sensor is disconnected, it will restart
        if(timer1>25){
            finish=1;
            DDRD|=0x04;    //PORTD.2 is output
            PORTD.2=1;
            GICR&=0xBF;    //turn off interrupt0
            timer1=0;
            sensor_connection=0;    //sensor is disconnected 
        }
        /////////////////////////////////////////////
        //Calculation of temperature and humidity
        if(calculate==1){
            temp_humi=decode(tcnt);
            if(temp_humi!=0){
                temperature_sign=(temp_humi/32768)&0x01;
                temperature=temp_humi & 0x00007FFF;
                //////////////////////////update
                if(temperature_sign==1)temperature*=(-1);
                temperature=temperature+(Correction_T*10);
                if(temperature<0){
                    temperature_sign=1;
                    temperature*=(-1);
                }
                    else temperature_sign=0;
                //////////////////////////update
                humidity=(temp_humi/65536) & 0x0000FFFF;
                /////////////////////////update
                humidity=humidity+(Correction_H*10);
                if(humidity<0)humidity=0;
                /////////////////////////update
                if(humidity>990)humidity=990;
            }
            sensor_connection=1;    //sensor is connected
            first_Er=0;
            calculate=0;
            finish=1;
        }
        /////////////////////////////////////////////
        //Menu design
        switch (state){
            case 0:{
                if(sensor_connection==1){
                    PORTB.1=0;
                    PORTB.2=1;
                    new_display=((temperature+4)/100)%10;
                    new_display*=256;
                    new_display|=((temperature+4)/10)%10;
                    sign_display=temperature_sign;
                    if(PINC.2==0){state=1;timer0=0;}
                    while(PINC.2==0){}
                }else{
                     new_display=0x0E0F;
                     sign_display=0;
                     PORTB.1=1;
                     PORTB.2=1;
                }
                if(PINC.3==0){state=2;timer0=0;}
                while(PINC.3==0){}
            }
            break;
            case 1:{
                if(sensor_connection==1){
                    PORTB.2=0;
                    PORTB.1=1;
                    new_display=((humidity+4)/100)%10;
                    new_display*=256;
                    new_display|=((humidity+4)/10)%10;
                    sign_display=0;
                    if(PINC.2==0){state=0;timer0=0;}
                    while(PINC.2==0){}
                }else{
                     new_display=0x0E0F;
                     sign_display=0;
                     PORTB.1=1;
                     PORTB.2=1;    
                }
                if(PINC.3==0){state=2;timer0=0;}
                while(PINC.3==0){}
            }
            break;
            case 2:{
                PORTB.2=0;
                PORTB.1=0;
                new_display=0x0C0A;
                sign_display=0;
                if(PINC.3==0){state=4;timer0=0;}
                while(PINC.3==0){}
                if(PINC.1==0){state=3;timer0=0;}
                while(PINC.1==0){}
            }
            break;
            case 3:{
                if(High_temperature<0){
                        sign_display=1;
                        new_display=((High_temperature*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(High_temperature*(-1))%10;
                }else{
                    sign_display=0;
                    new_display=((High_temperature)/10)%10;
                    new_display*=256;
                    new_display|=(High_temperature)%10;
                }
                
                if(PINC.0==0 && High_temperature<79){
                    timer0=0;
                    High_temperature++;
                    if(High_temperature<0){
                        sign_display=1;
                        new_display=((High_temperature*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(High_temperature*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((High_temperature)/10)%10;
                        new_display*=256;
                        new_display|=(High_temperature)%10;
                    }   
                }
                while(PINC.0==0){}
                if(PINC.4==0 && High_temperature>(Low_temperature)){
                    timer0=0;
                    High_temperature--;
                    if(High_temperature<0){
                        sign_display=1;
                        new_display=((High_temperature*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(High_temperature*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((High_temperature)/10)%10;
                        new_display*=256;
                        new_display|=(High_temperature)%10;
                    }    
                }
                while(PINC.4==0){}
                if(PINC.1==0){
                    state=2;
                    timer0=0;
                    High_temperature_EEPROM=High_temperature;
                    delay_ms(10);
                }
                while(PINC.1==0){}
            }
            break;
            case 4:{
                new_display=0x0D0A;
                sign_display=0;
                if(PINC.3==0){state=6;timer0=0;}
                while(PINC.3==0){}
                if(PINC.1==0){state=5;timer0=0;}
                while(PINC.1==0){}
            }
            break;
            case 5:{
                if(Low_temperature<0){
                        sign_display=1;
                        new_display=((Low_temperature*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Low_temperature*(-1))%10;
                }else{
                    sign_display=0;
                    new_display=((Low_temperature)/10)%10;
                    new_display*=256;
                    new_display|=(Low_temperature)%10;
                }   
                
                if(PINC.0==0 && Low_temperature<(High_temperature)){
                    timer0=0;
                    Low_temperature++;
                    if(Low_temperature<0){
                        sign_display=1;
                        new_display=((Low_temperature*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Low_temperature*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((Low_temperature)/10)%10;
                        new_display*=256;
                        new_display|=(Low_temperature)%10;
                    }    
                }
                while(PINC.0==0){}
                if(PINC.4==0 && Low_temperature>(-39)){
                    timer0=0;
                    Low_temperature--;
                    if(Low_temperature<0){
                        sign_display=1;
                        new_display=((Low_temperature*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Low_temperature*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((Low_temperature)/10)%10;
                        new_display*=256;
                        new_display|=(Low_temperature)%10;
                    }    
                }
                while(PINC.4==0){}
                if(PINC.1==0){
                    state=4;
                    timer0=0;
                    Low_temperature_EEPROM=Low_temperature;
                    delay_ms(10);
                }
                while(PINC.1==0){}
            }
            break;
            case 6:{
                new_display=0x0C0B;
                if(PINC.3==0){state=8;timer0=0;}
                while(PINC.3==0){}
                if(PINC.1==0){state=7;timer0=0;}
                while(PINC.1==0){}
            }
            break;
            case 7:{
                new_display=((High_humidity)/10)%10;
                new_display*=256;
                new_display|=High_humidity%10;
                sign_display=0;
                if(PINC.0==0 && High_humidity<99){
                    timer0=0;
                    High_humidity++;
                    new_display=((High_humidity)/10)%10;
                    new_display*=256;
                    new_display|=High_humidity%10;    
                }
                while(PINC.0==0){}
                if(PINC.4==0 && High_humidity>(Low_humidity)){
                    timer0=0;
                    High_humidity--;
                    new_display=((High_humidity)/10)%10;
                    new_display*=256;
                    new_display|=High_humidity%10;    
                }
                while(PINC.4==0){}
                if(PINC.1==0){
                    state=6;
                    timer0=0;
                    High_humidity_EEPROM=High_humidity;
                    delay_ms(10);
                }
                while(PINC.1==0){}
            }
            break;
            case 8:{
                new_display=0x0D0B;
                if(PINC.3==0){state=10;timer0=0;}//<<update>>//
                while(PINC.3==0){}
                if(PINC.1==0){state=9;timer0=0;}
                while(PINC.1==0){}
            }
            break;
            case 9:{
                new_display=((Low_humidity)/10)%10;
                new_display*=256;
                new_display|=Low_humidity%10;
                if(PINC.0==0 && Low_humidity<(High_humidity)){
                    timer0=0;
                    Low_humidity++;
                    new_display=((Low_humidity)/10)%10;
                    new_display*=256;
                    new_display|=Low_humidity%10;    
                }
                while(PINC.0==0){}
                if(PINC.4==0 && Low_humidity>0){
                    timer0=0;
                    Low_humidity--;
                    new_display=((Low_humidity)/10)%10;
                    new_display*=256;
                    new_display|=Low_humidity%10;    
                }
                while(PINC.4==0){}
                if(PINC.1==0){
                    state=8;
                    timer0=0;
                    Low_humidity_EEPROM=Low_humidity;
                    delay_ms(10);    
                }
                while(PINC.1==0){}
            }
            break;
            /////////////////////update
            case 10:{
                new_display=0x110A;
                if(PINC.3==0){state=12;timer0=0;}
                while(PINC.3==0){}
                if(PINC.1==0){state=11;timer0=0;}
                while(PINC.1==0){}
            }
            break;
            case 11:{
                if(Correction_T<0){
                        sign_display=1;
                        new_display=((Correction_T*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Correction_T*(-1))%10;
                }else{
                    sign_display=0;
                    new_display=((Correction_T)/10)%10;
                    new_display*=256;
                    new_display|=(Correction_T)%10;
                }   
                
                if(PINC.0==0 && Correction_T<10){
                    timer0=0;
                    Correction_T++;
                    if(Correction_T<0){
                        sign_display=1;
                        new_display=((Correction_T*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Correction_T*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((Correction_T)/10)%10;
                        new_display*=256;
                        new_display|=(Correction_T)%10;
                    }    
                }
                while(PINC.0==0){}
                if(PINC.4==0 && Correction_T>(-10)){
                    timer0=0;
                    Correction_T--;
                    if(Correction_T<0){
                        sign_display=1;
                        new_display=((Correction_T*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Correction_T*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((Correction_T)/10)%10;
                        new_display*=256;
                        new_display|=(Correction_T)%10;
                    }    
                }
                while(PINC.4==0){}
                if(PINC.1==0){
                    state=10;
                    timer0=0;
                    Correction_T_EEPROM=Correction_T;
                    delay_ms(10);
                }
                while(PINC.1==0){}
            }
            break;
            case 12:{
                new_display=0x110B;
                if(PINC.3==0){state=0;timer0=0;}
                while(PINC.3==0){}
                if(PINC.1==0){state=13;timer0=0;}
                while(PINC.1==0){}
            }
            break;
            case 13:{
                if(Correction_H<0){
                        sign_display=1;
                        new_display=((Correction_H*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Correction_H*(-1))%10;
                }else{
                    sign_display=0;
                    new_display=((Correction_H)/10)%10;
                    new_display*=256;
                    new_display|=(Correction_H)%10;
                }   
                
                if(PINC.0==0 && Correction_H<10){
                    timer0=0;
                    Correction_H++;
                    if(Correction_H<0){
                        sign_display=1;
                        new_display=((Correction_H*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Correction_H*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((Correction_H)/10)%10;
                        new_display*=256;
                        new_display|=(Correction_H)%10;
                    }    
                }
                while(PINC.0==0){}
                if(PINC.4==0 && Correction_H>(-10)){
                    timer0=0;
                    Correction_H--;
                    if(Correction_H<0){
                        sign_display=1;
                        new_display=((Correction_H*(-1))/10)%10;
                        new_display*=256;
                        new_display|=(Correction_H*(-1))%10;
                    }else{
                        sign_display=0;
                        new_display=((Correction_H)/10)%10;
                        new_display*=256;
                        new_display|=(Correction_H)%10;
                    }    
                }
                while(PINC.4==0){}
                if(PINC.1==0){
                    state=12;
                    timer0=0;
                    Correction_H_EEPROM=Correction_H;
                    delay_ms(10);
                }
                while(PINC.1==0){}
            }
            break;
            /////////////////////update
            default:{}
        }
        /////////////////////////////////////////////
        //Control the relays
        if((((humidity+4)/10)<Low_humidity && relay1==0) || sensor_connection==0){
            if(sensor_connection==1){
                PORTD.3=0;
                relay1=1;
                relay=1;    //for re-display on 7segments
            }else{
                PORTD.3=1;
                relay1=0;
             } 
        }
        
        if(((humidity+4)/10)>High_humidity && relay1==1){
            PORTD.3=1;
            relay1=0;
            relay=1;    //for re-display on 7segments
        }
        
        if(temperature_sign==1)temperature_with_sign=((temperature+4)/10)*(-1);
            else temperature_with_sign=((temperature+4)/10);
            
        if((temperature_with_sign>High_temperature && relay2==0) || sensor_connection==0){
            if(sensor_connection==1){
                PORTD.4=0;
                relay2=1;
                relay=1;    //for re-display on 7segments
            }else{
                PORTD.4=1;
                relay2=0;
             } 
        }
        
        if(temperature_with_sign<Low_temperature && relay2==1){
            PORTD.4=1;
            relay2=0;
            relay=1;    //for re-display on 7segments
        }
        /////////////////////////////////////////////
        //re-display on 7segments to remove noise
        if(timer1==5 && (relay==1 || (sensor_connection==0 && first_Er==0))){
            if(sensor_connection==0)first_Er=1;
            old_display=0;
            relay=0;
        }
        /////////////////////////////////////////////
        if(new_display!=old_display){
            old_display=new_display;
            shiftregister(bin2seg(new_display & 0x00FF));
            shiftregister(bin2seg((new_display/256) & 0x00FF));
            PORTB.0=sign_display;
        }
      }
}


char bin2seg(char in){
    char out=0xFC;
    switch (in) {
        case 0x01: out=0x60;
        break;
        case 0x02: out=0xDA;
        break;
        case 0x03: out=0xF2;
        break;
        case 0x04: out=0x66;
        break;
        case 0x05: out=0xB6;
        break;
        case 0x06: out=0xBE;
        break;
        case 0x07: out=0xE0;
        break;
        case 0x08: out=0xFE;
        break;
        case 0x09: out=0xF6;
        break;
        case 0x0A: out=0x1E;//t
        break;
        case 0x0B: out=0x2E;//h
        break;
        case 0x0C: out=0x6E;//H
        break;
        case 0x0D: out=0x1C;//L
        break;
        case 0x0E: out=0x9E;//E
        break;
        case 0x0F: out=0x0A;//r
        break;
        case 0x11: out=0x9C;//C
        break; 
        default: out=0xFC;
    };
    return out;
}
void shiftregister(char in){ 
    int i=0;
    PORTD.5=0;
    for(i=0;i<8;i++){
        PORTB.7=0;
        PORTD.6=0x01 & in;
        in=in/2;
        PORTB.7=1;
    }           
    PORTD.5=1;
}
unsigned long int decode(unsigned int time[43]){
    int i=0;
    char data[5]={0,0,0,0,0};
    char sum=0;
    unsigned long int x[2]={0,0};
    //unsigned long int temp_humi=0;
    
    for(i=3;i<43;i++){
        if((time[i]-time[i-1])<95){
            data[(i-3)/8]*=2;
            x[(i-3)/32]*=2;     
        }else{
            data[(i-3)/8]*=2;
            data[(i-3)/8]|=0x01;
            x[(i-3)/32]*=2;
            x[(i-3)/32]|=0x01;
        }
        }
    sum=data[0]+data[1]+data[2]+data[3];
    if(sum==data[4]){
        return x[0];
    }else return 0;            
}
