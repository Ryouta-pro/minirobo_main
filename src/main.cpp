#include "iostream"
#include "mbed.h"
#include <cmath>
# include <bits/stdc++.h>
BufferedSerial pc(USBTX, USBRX, 115200);

int16_t pwm[4] = {0, 0, 0, 0};

int main()
{   
    float omuni_value = 10000;
    char buf[64];
    float x_coordinate = 0;
    float y_coordinate = 0;
    float x_coordinate_right = 0;

    CAN can(PB_12, PB_13, (int)1e6); // canを出力するピンを指定
    CANMessage msg;// 変数「msg」の作成
    while (1)
    {
        if(pc.readable()){
            int num = pc.read(buf, sizeof(buf) - 1);
            if(num>0){
                buf[num] = '\0';
                
                if(buf[num-1] == '\n' || buf[num-1] == '\r'){
                    buf[num - 1] = '\0';
                }
                int number = atoi(buf);

                if(number < 256){
                    x_coordinate = number / 255;
                    if (number >= 117 && number <= 137)
                    {
                        x_coordinate = 0;
                    }                    
                }else if (number < 512){
                    y_coordinate = (number-256) / 255;
                    if (number - 256 >= 117 && number - 256 <= 137)
                    {
                        y_coordinate = 0;
                    }  
                }else if (number < 768){
                    x_coordinate_right = (number - 512) / 255;
                    if (number - 512 >= 117 && number - 512 <= 137)
                    {
                        x_coordinate_right = 0;
                    }  
                }

            }
        }
        // ThisThread::sleep_for(chrono::milliseconds(10));

        float power = (pow(x_coordinate,2) + pow(y_coordinate,2),0.5);
        float angle = atan(y_coordinate/x_coordinate);     
        // float angle = atan(y_coordinate/x_coordinate);
        // 単位円に関するベクトルの考え方によりsin-45,cos-45,sin-45,sin-45=sin-45,sin45,sin-45,sin45
        // モーターの回転を考慮すると(sinθに180を足し-sinθとする)sin135,sin45,sin-45,sin225
        int tire_angle[4] = {135,45,-45,225};

        for (int i = 0; i < 4; i++)
        {
            int num = (int)(sin(M_PI/180*(tire_angle[i] + angle)) * omuni_value * power);     
            printf("%d\n",i);
            printf("%d\n",num);
            pwm[i] = num + (x_coordinate_right * omuni_value);

            if (pwm[i] > 20000)
            {
                printf("hight_dangerous");
                pwm[i] = 20000;
            }else if (pwm[i] < -20000)
            {
                printf("low_dangerous");
                pwm[i] = -20000;                
            }
        }

        CANMessage msg(3, (const uint8_t *)pwm, 8); //特に理由がない限りwhile直下
        can.write(msg); //特に理由がない限りwhile直下
    }
} 





// #include "iostream"
// #include "mbed.h"
// BufferedSerial pc(USBTX, USBRX, 115200);
// DigitalIn button1(BUTTON1,PullUp);	

// int16_t pwm[4] = {0, 0, 0, 0};

// int main()
// {
//     CAN can(PB_12, PB_13, (int)1e6); // canを出力するピンを指定
//     CANMessage msg;// 変数「msg」の作成

//     while (1)
//     {
//         int click_check;
//         if(button1 == 0){
//             click_check = 1;
//         }else{
//             click_check = 0;
//         }

//         pwm[0] = 10000 * click_check;
//         pwm[1] = -10000 * click_check;
//         printf("%d",pwm[0]);
//         printf("%d",pwm[1]);

//         CANMessage msg(4, (const uint8_t *)pwm, 8); //特に理由がない限りwhile直下
//         can.write(msg); //特に理由がない限りwhile直下
//     }
// } 

// #include "iostream"
// #include "mbed.h"
// #include <cmath>
// BufferedSerial pc(USBTX, USBRX, 115200);
// // DigitalIn button0(PA_0,PullUp);
// DigitalIn button0(BUTTON1,PullUp);	

// int16_t pwm[4] = {0, 0, 0, 0};

// int main()
// {   
//     float omuni_value = 15000;
//     float angle = 270;

//     while (1)
//     {
//         float tire_angle[4] = {45,-45,45,-45};
//         // int num_change = button0.read();
//         int click_check = button0.read();


//         if(click_check == 0){
//             angle += 5;
//         }
        
//         float pi = 3.1415926535;
//         printf("%d\n",(int)angle);
//         for (int i = 0; i < 4; i++)
//         {
//             int num = (int)(sin(pi/180*(tire_angle[i] + angle)) * omuni_value);
//             if (num > 20000)
//             {
//                 printf("出力がやばい");
//                 num = 15000;
//             }else if (num < -20000)
//             {
//                 printf("出力がやばい");
//                 num = -15000;                
//             }
//             printf("%d",i);
//             printf("--");
//             printf("%d\n",num);
//             pwm[i] = num;
//         }
//     }
// } 