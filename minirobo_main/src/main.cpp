// かわった！
#include "mbed.h" // mbed.hライブラリのインクルード
#include "iostream"

BufferedSerial pc(USBTX, USBRX, 115200);
DigitalIn button0(PA_0,PullUp);
DigitalIn button1(PA_1,PullUp);	
DigitalIn button2(BUTTON1,PullUp);	

int16_t pwm[4] = {0, 0, 0, 0}; // pwm配列

int main()
{
  int output = 10000;
  CAN can(PA_11, PA_12, (int)1e6); // canを出力するピンを指定
  CANMessage msg;// 変数「msg」の作成
  while (1){ //無限ループ

        // 12000 -30000 くらいまで

        int read0 = button0.read();
        int read1 = button1.read();
        int read2 = button2.read();

        if(read0 == 0){
            output = 10000;
        }else if(read1 == 0){
            output = -10000;
        }        

        pwm[0] = output;
        pwm[1] = output;
        pwm[2] = -output;
        pwm[3] = -output;

        if (read2 == 0)
        {
            CANMessage msg(3, (const uint8_t *)pwm, 8); //特に理由がない限りwhile直下
            can.write(msg); //特に理由がない限りwhile直下
        }
  }
}