#include <led.h>

idata unsigned char temp_1=0x00;
idata unsigned char temp_1_old=0xff;

//ucled是且只能是0/1
void Led_Disp(unsigned char *ucLed)
{
	unsigned char temp; // 用于P2口操作的临时变量

	// 1. 将8个独立的0/1值合并成一个8位的字节(temp_1)
	//    例如，如果ucLed = {1,0,1,0,0,0,0,0}, temp_1 将变为 00000101b = 0x05
	temp_1 = 0x00; // 先清零
	temp_1 = (ucLed[0] << 0) | (ucLed[1] << 1) | (ucLed[2] << 2) | (ucLed[3] << 3) |
			 (ucLed[4] << 4) | (ucLed[5] << 5) | (ucLed[6] << 6) | (ucLed[7] << 7);

	// 2. 状态改变检测：只有当期望的LED状态与上一次设置的状态不同时，才执行硬件操作
	if (temp_1 != temp_1_old)
	{
		// 3. 更新硬件
		// P0口写入temp_1的反码。因为LED是共阳极连接，低电平(0)点亮，高电平(1)熄灭。
		// 例如，要点亮LED1(ucLed[0]=1), temp_1的bit0为1, ~temp_1的bit0则为0，输出低电平点亮LED。
		P0 = ~temp_1;

		// 使用138译码器选择LED外设组（Y4输出，地址100）
		temp = P2 & 0x1f;	// 保留P2低5位
		temp = temp | 0x80; // 设置P2高3位为100
		P2 = temp;			// 选中LED锁存器
		temp = P2 & 0x1f;	// 恢复P2高3位为000
		P2 = temp;			// 取消选择，完成数据锁存

		// 4. 更新状态缓存
		temp_1_old = temp_1;
	}
}	
void Led_Off()
{
	unsigned char temp;
	P0=0xff;
	temp=P2&0x1f;
	temp=temp|0x80;
	P2=temp;
	temp=P2&0x1f;
	P2=temp;
		
	temp_1_old=0x00;//关闭LED后将old变为关闭
}
	
idata unsigned char temp_2=0x00;
idata unsigned char temp_2_old=0xff;


void Beep(bit enable)//蜂鸣器
{
	unsigned char temp;
	if(enable)temp_2|=0x40;
	else
		temp_2&=(~0x40);
	if(temp_2!=temp_2_old)
	{
		P0=temp_2;
		temp=P2&0x1f;
		temp=temp|0xa0;
		P2=temp;
		temp=P2&0x1f;
		P2=temp;
			
		temp_2_old=temp_2;
	}
}

void Motor(bit enable)
{
	unsigned char temp;
	if(enable)temp_2|=0x20;
	else
		temp_2&=(~0x20);
	if(temp_2!=temp_2_old)
	{
		P0=temp_2;
		temp=P2&0x1f;
		temp=temp|0xa0;
		P2=temp;
		temp=P2&0x1f;
		P2=temp;
			
		temp_2_old=temp_2;
	}
}

void Ready(bit enable)
{
	unsigned char temp;
	if(enable)temp_2|=0x10;
	else
		temp_2&=(~0x10);
	if(temp_2!=temp_2_old)
	{
		P0=temp_2;
		temp=P2&0x1f;
		temp=temp|0xa0;
		P2=temp;
		temp=P2&0x1f;
		P2=temp;
			
		temp_2_old=temp_2;
	}
}


