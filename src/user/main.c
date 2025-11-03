#include <STC15F2K60S2.H>

#include "led.h"

pdata unsigned char ucLed[8]={0,1,1,1,0,1,0,1};

int	main()
{
	
	Led_Disp(ucLed);
	Beep(1);
	Motor(1);
	Ready(1);
	while(1)
	{
		
	}
	return 0;
}
