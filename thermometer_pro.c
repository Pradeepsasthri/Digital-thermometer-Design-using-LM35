/*
 * File:   lm35.c
 * Author: HP
 *
 * Created on 17 October, 2025, 12:42 PM
 */

#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

#include <xc.h>
 int a,b,c,d,e,f,g,h,i,j,k,l,m,n,precent=0,volt=0;
 int long temp=0;
 
void delay(unsigned int t)
{
    while(t--);
    
}
void enable()
{
    RE1=1;
    delay(5000);
    RE1=0;
    delay(5000);
}
void lcd(char rs,char data)
{
    RE0=rs;
    PORTD=data;
    enable();
}
void fun()
{
      GO=1;
        while(GO==1);
        a=ADRESL;
        b=ADRESH;
        
         if(b==0)
        {
            temp=a;//1023
        }
        if(b==1)
        {
            temp=a+256;
        }
        if(b==2)
        {
            temp=a+512;
        }
        if(b==3)
        {
            temp=a+768;
        }
       
        
         c=temp/1000;
        d=temp%1000;
        e=d/100;
        f=d%100;
        g=f/10;
        h=f%10;
   
       
        lcd(0,0x88);  
        lcd(1,c+48);
        lcd(1,e+48);
        lcd(1,g+48);
        lcd(1,h+48);
        
     volt=(temp*150)/1023;
     i=volt/100;
     j=volt%100;
     k=j/10;
     l=j%10;
   
}
void string(char *data)
{
    while(*data)
    {  
        lcd(1,*data++);
    } 
}
void main() 
{
    PORTA=PORTB=PORTC=PORTD=PORTE=0X00;
    TRISA=0X03;
    TRISB=TRISC=0X00;
    TRISD=TRISE=0X00;
    ANSEL=0X01;
    ANSELH=0X00;
    ADCON0=0X81;
    ADCON1=0x90;
    
    lcd(0,0x38);
    lcd(0,0x0E);
 
    while(1)
    {
         fun();
         
         if(RA1==1)   
         {
           
        precent=(150*temp)/1023;
        i=precent/10;
        j=precent%10;
        k=i/10;
        l=i%10;
        lcd(0,0xc0);
        lcd(1,k+48);
        lcd(1,l+48);
        lcd(1,j+48);
        lcd(1,'c'); 
        if(precent<39)
        {
        
        RC0=0;
        RB0=0;
        lcd(0,0xC5);
        string("Normal temp");
        }
         if(precent>39) 
            {
            
             RC0=1;
             delay(5000);
             RC0=0;
             delay(5000);
             RB0=1;
             
             lcd(0,0xC6);
             string("Not normal");
             
            }   
         }     
   }
   
    return;
}

    
