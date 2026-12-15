
#include "BufferRing.h"

static uint8_t Buffer[BUFFER_SIZE + 1]; // It needs 1 extra byte to difference full and empty
static uint8_t next = 0;
static uint8_t first = 0;

uint8_t isFull(void){
	if (getNumberOfElements() == BUFFER_SIZE){
		return 1;
	}else{
		return 0;
	}
}
	
uint8_t isEmpty(void){
	if ( next == first ){
		return 1;
	}else{
		return 0;
	}	
}
	
uint8_t getElement(void){
	uint8_t theElement = 0;
	if (! isEmpty()){	 
		theElement =  Buffer[first];	
		if ( first != BUFFER_SIZE ){
			first++;
		}else{
			first = 0;
		}		
	}

	return theElement;// Return 0 always if it is empty, must be checked before
}

uint8_t addElement(uint8_t data){	
	if (!isFull()){
		 Buffer[next] = data;
		 if ( next != BUFFER_SIZE ){
			next++;
		 }else{
			 next = 0;
		 }
		return 1;
	}else{
		return 0;
	}	
}

uint8_t getNumberOfElements(void){	
	if (next >= first){
		return (next - first);
	}else{
		return (BUFFER_SIZE - next + first);
	}	
}

void emptyBuffer(void){
    next=0;
    first=0;
}
