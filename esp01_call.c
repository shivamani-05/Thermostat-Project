#include "delay.h"
#include "lcd_defines.h"
#include "esp01.h"
#include "uart.h"
#include "eeprom.h"

/* External variables */
extern char buff[300];
extern int i;

/* Function to initialize ESP01 module: AT handshake + join WiFi */
void init_esp01()
{
        int cnt=0,ret,ncnt=0,tot=0;

        /* Check AT communication */
        while(1)
        {
                ret=esp01_connectAP_AT();

                if(ret==1)
                {
                        break;
                }
                else if(ret==0)
                {
                        cnt++;
                        tot++;
                }
                else
                {
                        ncnt++;
                        tot++;
                }

                if(tot>=5)
                {
                        cmd_lcd(0x01);
                        string_lcd("ESP01 not");
                        cmd_lcd(0xc0);
                        string_lcd("responding");
                        delay_ms(3000);
                        cmd_lcd(0x01);
                        return;
                }

                delay_ms(1000);
        }

        /* Disable echo */
        tot=0;
        while(1)
        {
                ret=esp01_connectAP_ATE0();

                if(ret==1)
                {
                        break;
                }

                tot++;

                if(tot>=5)
                {
                        break; /* not critical, continue anyway */
                }

                delay_ms(1000);
        }

        /* Configure single TCP connection mode */
        tot=0;
        while(1)
        {
                ret=esp01_connectAP_TCP_MODE();

                if(ret==1)
                {
                        break;
                }

                tot++;

                if(tot>=5)
                {
                        cmd_lcd(0x01);
                        string_lcd("ESP01 config");
                        cmd_lcd(0xc0);
                        string_lcd("failed");
                        delay_ms(3000);
                        cmd_lcd(0x01);
                        return;
                }

                delay_ms(1000);
        }

        /* Disconnect any previous WiFi association */
        esp01_connectAP_QUIT_AP();

        /* Join the configured WiFi network */
        tot=0;
        while(1)
        {
                ret=esp01_connectAP_JOIN_AP();

                if(ret==1)
                {
                        cmd_lcd(0x01);
                        string_lcd("WiFi connected");
                        delay_ms(1000);
                        cmd_lcd(0x01);
                        return;
                }

                tot++;

                if(tot>=5)
                {
                        cmd_lcd(0x01);
                        string_lcd("WiFi connect");
                        cmd_lcd(0xc0);
                        string_lcd("failed");
                        delay_ms(3000);
                        cmd_lcd(0x01);
                        return;
                }

                delay_ms(2000);
        }
}

/* Function to upload data to ThingSpeak (main data channel),
   with LCD status messages and a short retry loop.            */
void update_data(int field,int num)
{
        int tot=0,ret;

        cmd_lcd(0x01);

        if(field==1)
        {
                string_lcd("Uploading...");
                cmd_lcd(0xc0);
                string_lcd("Temperature");
        }
        else if(field==2)
        {
                string_lcd("Uploading...");
                cmd_lcd(0xc0);
                string_lcd("Temp Alert!");
        }
        else if(field==3)
        {
                string_lcd("Uploading...");
                cmd_lcd(0xc0);
                string_lcd("Set Point");
        }

        while(1)
        {
                ret=esp01_sendToThingspeak(field,num);

                if(ret==1)
                {
                        break;
                }

                tot++;

                if(tot>=3)
                {
                        cmd_lcd(0x01);
                        string_lcd("Cloud upload");
                        cmd_lcd(0xc0);
                        string_lcd("failed");
                        delay_ms(2000);
                        break;
                }

                delay_ms(1000);
        }

        cmd_lcd(0x01);
}

/* Poll the dedicated set-point entry channel on ThingSpeak.
   If the value read differs from the current set point, adopt
   it and store it in EEPROM so it survives a power loss.

   Returns: 1 = set point updated, 0 = unchanged, -1 = read failed. */
int sync_cloud_setpoint(unsigned int *set_point)
{
        int cloud_val;

        cloud_val = esp01_readThingspeakField(SP_CHANNEL_ID, SP_FIELD, SP_READ_API_KEY);

        if(cloud_val == -9999)
        {
                return -1;
        }

        if((cloud_val < 0) || (cloud_val > 150))
        {
                /* Out-of-range / garbage reading, ignore it */
                return -1;
        }

        if((unsigned int)cloud_val == *set_point)
        {
                return 0;
        }

        *set_point = (unsigned int)cloud_val;

        byte_write(SA, 0x77, (char)(*set_point));

        cmd_lcd(0x01);
        string_lcd("Set point updated");
        cmd_lcd(0xc0);
        string_lcd("from cloud");
        delay_ms(1500);
        cmd_lcd(0x01);

        return 1;
}
