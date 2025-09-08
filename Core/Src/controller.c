#include "main.h"
#include "controller.h"
#include "dwin_driver.h"
#include "rtc.h"
#include "rtc_driver.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static uint8_t dwin_rx_buffer[64]; 
static uint16_t dwin_rx_len = 0;
static volatile bool new_data_received = false;
int16_t received_value = 0;

void Tela_ON_OFF(void);

void Process_Controller(void)
{

	if (!new_data_received)
	{
			return; 
	}
	
	new_data_received = false;
	
	if (dwin_rx_len < 6 || dwin_rx_buffer[0] != 0x5A || dwin_rx_buffer[1] != 0xA5)
	{
			return; 
	}
	if (dwin_rx_buffer[3] == 0x83)
	{
			uint16_t vp_address = (dwin_rx_buffer[4] << 8) | dwin_rx_buffer[5];
			
			if (dwin_rx_len >= 9) 
			{
					received_value = (dwin_rx_buffer[7] << 8) | dwin_rx_buffer[8];
			}
			
			switch (vp_address)
			{
				case OFF              : Tela_ON_OFF();                    break;
				case SELECT_GRAIN     : printf("Case Select Grain\n\r");  break;
				case DESCARTA_AMOSTRA : printf("Descarta graos\n\r");     break;
				case PRINT            : printf("Botao print\n\r");        break;
				
				case SET_TIME         : Set_Just_Time(dwin_rx_buffer, dwin_rx_len);    break;
				case SENHA_CONFIG     : printf("Senha inserida\n\r");     break;
				
				default:
					break;
			}
	}
}

/******************************************************************************************
******************************************************************************************/

void Controller_DwinCallback(const uint8_t* data, uint16_t len)
{
    if (len > 0 && len < sizeof(dwin_rx_buffer))
    {
        memcpy(dwin_rx_buffer, data, len);
        dwin_rx_len = len;
        new_data_received = true;
    }
}

void Tela_ON_OFF(void)
{
	if (received_value == 0x0010)
	{
		DWIN_Driver_WriteRawBytes(CMD_AJUSTAR_BACKLIGHT_10, sizeof(CMD_AJUSTAR_BACKLIGHT_10));
		DWIN_Driver_SetScreen(SYSTEM_STANDBY);
		printf("Desliga bakclight\n\r");
	}
	else
	{
		DWIN_Driver_WriteRawBytes(CMD_AJUSTAR_BACKLIGHT_100, sizeof(CMD_AJUSTAR_BACKLIGHT_100));
		DWIN_Driver_SetScreen(PRINCIPAL);
		printf("Religa backlight\n\r");
	}
}