void port_init() //port initialisation
{
  volatile unsigned char *porta_dir=(volatile unsigned char *) 0x21; 
  volatile unsigned char *portb_dir=(volatile unsigned char *) 0x24; //top display
  *porta_dir=0xFF;
  *portb_dir=0xFF;

  volatile unsigned char *portc_dir=(volatile unsigned char *) 0x27; 
  volatile unsigned char *porte_dir=(volatile unsigned char *) 0x2D; //bottom display
  *portc_dir=0xFF;
  *porte_dir=0xFF;

}
void porta_out(unsigned char clock_data)//port a output
{
  volatile unsigned char *porta_out=(volatile unsigned char *) 0x22; //top display
  *porta_out=clock_data;
}
void porte_out(unsigned char clock_data)//port e output
{
  volatile unsigned char *porte_out=(volatile unsigned char *) 0x2E;//bottom display
  *porte_out=clock_data;
}
void portb_out(unsigned char data)//port b output
{
  volatile unsigned char *portb_out=(volatile unsigned char *) 0x25;//top display
  *portb_out=data;
}
void portc_out(unsigned char data)//port c output
{
  volatile unsigned char *portc_out=(volatile unsigned char *) 0x28;//bottom display
  *portc_out=data;
}
void delay1()
{
  for(volatile unsigned char i=0;i<10;i++);
}
void clock1_cycle()
{
  porta_out(0x01);
  delay1();
  //delayMicroseconds(500);
  porta_out(0x00);
  delay1();
  //delayMicroseconds(500);
}
void clock2_cycle()
{
  porte_out(0x01);
  delay1();
  //delayMicroseconds(500);
  porte_out(0x00);
  delay1();
  //delayMicroseconds(500);
}
void chip1_select()
{
  portb_out(0x02);
  delay1();
  //delayMicroseconds(500);
   portb_out(0x00);
   delay1();
  //delayMicroseconds(500);
}
void chip2_select()
{
  portc_out(0x02);
  delay1();
  //delayMicroseconds(500);
   portc_out(0x00);
   delay1();
  //delayMicroseconds(500);
}
void display1(unsigned char row_select1,unsigned char column_select1,unsigned char module_select1)
{
for(volatile unsigned char i=0;i<8;i++)
{
portb_out(((row_select1<<i)&0x80)>>7);
clock1_cycle();
}
for(volatile unsigned char i=0;i<8;i++)
{
portb_out(((column_select1<<i)&0x80)>>7);
clock1_cycle();
}
while(--module_select1)
{
  for(volatile unsigned char i=0;i<8;i++)
{
portb_out((0)>>7);
clock1_cycle();
}
for(volatile unsigned char i=0;i<8;i++)
{
portb_out((0)>>7);
clock1_cycle();
}
}
chip1_select();
}
void display2(unsigned char row_select2,unsigned char column_select2,unsigned char module_select2)
{
for(volatile unsigned char i=0;i<8;i++)
{
portc_out(((row_select2<<i)&0x80)>>7);
clock2_cycle();
}
for(volatile unsigned char i=0;i<8;i++)
{
portc_out(((column_select2<<i)&0x80)>>7);
clock2_cycle();
}
while(--module_select2)
{
  for(volatile unsigned char i=0;i<8;i++)
{
portc_out((0)>>7);
clock2_cycle();
}
for(volatile unsigned char i=0;i<8;i++)
{
portc_out((0)>>7);
clock2_cycle();
}
}
chip2_select();
}
void delay2()
{
  for(volatile unsigned long i=0;i<600000;i++);
}
int main()
{
  port_init();
   volatile char a[]={0x7E,0x81,0x01,0x01,0x01,0x01,0x01,0x02 };
  
  volatile char b[]={0x7E,0x80, 0x80, 0x80, 0x80, 0x80,0x81,0x7E };
  
  volatile char c[]={0x7E,0x82, 0x82, 0x82, 0x82, 0x82,0x82,0x42};

 volatile char d[]={0x7E,0x82, 0x82, 0x82, 0x82, 0x82,0x82,0x7E};
 volatile char z[]={0,0,0,0,0,0,0,0};
  while(1)
  {
      for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,a[i],4);
      display2(j,b[i],4);
      display1(j,c[i],3);
      display2(j,d[i],3);
    }
    for(volatile long count=0;count<5000000;count++);
     for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,z[i],4);
      display2(j,z[i],4);
      display1(j,z[i],3);
      display2(j,z[i],3);
    }
  for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,a[i],3);
      display2(j,b[i],3);
      display1(j,c[i],2);
      display2(j,d[i],2);
    }
    delay2();
    for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,z[i],3);
      display2(j,z[i],3);
      display1(j,z[i],2);
      display2(j,z[i],2);
    }
    for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,a[i],2);
      display2(j,b[i],2);
      display1(j,c[i],1);
      display2(j,d[i],1);
    }
    delay2();
    for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,z[i],2);
      display2(j,z[i],2);
      display1(j,z[i],1);
      display2(j,z[i],1);
    }
    for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,a[i],1);
      display2(j,b[i],1);
    }
    delay2();
    for(volatile char i=0,j=1;i<8,j<9;j++,i++) 
    {
      display1(j,z[i],1);
      display2(j,z[i],1);
    }
    delay2();
}
}