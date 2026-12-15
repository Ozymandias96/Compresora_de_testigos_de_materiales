#include "funcionesUART.h"

void setupUART(uint32_t baud)
 {
    uint32_t brgh=(((uint32_t)FCY/baud)/16)-1;
    U1BRG=(uint16_t)brgh;
   
    U1MODEbits.USIDL=0;
    U1MODEbits.ALTIO=0;
    U1MODEbits.WAKE=0;
    U1MODEbits.LPBACK=0;
    U1MODEbits.ABAUD=0;
    U1MODEbits.PDSEL0=0;
    U1MODEbits.PDSEL1=0;
    U1MODEbits.STSEL=0;

    
    U1STAbits.UTXISEL=0;
    U1STAbits.UTXBRK=0;
    U1STAbits.UTXBF=0;
    U1STAbits.TRMT=1;
    U1STAbits.URXISEL=0; //Interrupcion cuando el caracter es recivido
    U1STAbits.ADDEN=0;
    U1STAbits.RIDLE=1;
    U1STAbits.PERR=0;
    U1STAbits.FERR=0;
    U1STAbits.OERR=0;
    U1STAbits.URXDA=0;
    IEC0bits.U1TXIE=0;  //Interrupcion TX deshabilitada
    IEC0bits.U1RXIE=1;  //Interrupcio RX habilitada
    U1MODEbits.UARTEN=1;//Habilitacion del UART1
    U1STAbits.UTXEN=1;
 }

void writeChar(unsigned char ch)
{
    U1TXREG = ch;
    while(!U1STAbits.TRMT); 
}



//Print****************************
void printText(const char *buffer)
{
  while (*buffer!=NULL) {
    writeChar(*buffer++);
  }
}

//Print****************************
void printTextLn(const char *buffer)
{
  while (*buffer!=NULL) {
    writeChar(*buffer++);
  }
  writeChar('\r');
  writeChar('\n');
}

//Print Number ************************

void printN(unsigned long n, uint8_t base)
{
  char buf[8 * sizeof(long) + 1]; // Assumes 8-bit chars plus zero byte.
  char *str = &buf[sizeof(buf) - 1];

  *str = '\0';

  // prevent crash if called with base == 1
  if (base < 2) base = 10;

  do {
    char c = n % base;
    n /= base;

    *--str = c < 10 ? c + '0' : c + 'A' - 10;

  } while(n);
  
   while (*str!='\0') {
    writeChar(*str);
    str++;
    }

}
void printNumber(long n, uint8_t base)
{
  if (base == 0) {
     writeChar(n);
  } else if (base == 10) {
    if (n < 0) {
      writeChar('-');
      n = -n;
      printN(n, 10);
    }else{
     printN(n, 10);
    }
  } else {
     printN(n, base);
  }
}
void printNumberLn(long n, uint8_t base)
{
    printNumber(n, base);
    writeChar('\r');
    writeChar('\n');
}

void printFloat(float n, uint8_t decimales)
{   
    if(decimales>5) decimales=5;
    int entero = n;
    int decim;
    if(n > 0)
        decim = (n-(float)entero)*pow(10, decimales);
    else
        decim = (-1.0f * (n-(float)entero))*pow(10, decimales);
    printNumber((long)entero, 10);
    printText(",");
    printNumber((long)decim, 10);
}

void printFloatLn(float n, uint8_t decimales)
{ 
    printFloat(n, decimales);
    writeChar('\r');
    writeChar('\n');
}

long parseInt(void)
{
  char ignore = NO_IGNORE_CHAR;
  
  uint8_t isNegative = 0;
  long value = 0;
  int c;

  c = getElement();
  // ignore non numeric leading characters
  if(c < 0){
    return 0; // zero returned if timeout
  }
  do{
    if(c == ignore)
      ; // ignore this character
    else if(c == '-')
      isNegative = 1;
    else if(c >= '0' && c <= '9')        // is c a digit?
      value = value * 10 + c - '0';
    c = getElement();
  }
  while( (c >= '0' && c <= '9') || c == ignore );

  if(isNegative)
    value = -value;
  return value;
}




