/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Mai Ngọc Phú
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Bản quyền (c) 2025 STMicroelectronics.
 * Phần mềm này được cấp phép theo BSD 3-Clause license.
 *
 ******************************************************************************
 */

#include "STM32F103C8.h"
#include "SClock.h"
#include "DELAYTIMER.h"
#include "I2C.h"
#include "LCD.h"
#include "PWM.h"
#include "UARTHC05.h"
#include "INTERRUPT.h"
#include "SRF05.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define STEP_ANGLE 5
#define ACTION_TIMEOUT 2000   // 2 giây
#define DISTANCE_THRESHOLD 15 // 15cm

int current_angle[5]= {0, 90, 90, 90, 90};
uint8_t slave_address = 0;
char mode_str[17] = "MANUAL";
uint32_t idle_counter = 0;   // đếm vòng lặp sau khi thao tác
bool show_full = true;       // cờ để biết đang hiển thị full góc hay không

// ---------------- LCD ----------------
void LCD_UpdateServos(void){
    char line[17];

    // Dòng 1: S1, S2
    lcd_put_cur(0,0);
    lcd_print("                ");
    snprintf(line,sizeof(line),"S1:%03d S2:%03d", current_angle[1], current_angle[2]);
    lcd_put_cur(0,0);
    lcd_print(line);

    // Dòng 2: S3, S4
    lcd_put_cur(1,0);
    lcd_print("                ");
    snprintf(line,sizeof(line),"S3:%03d S4:%03d", current_angle[3], current_angle[4]);
    lcd_put_cur(1,0);
    lcd_print(line);

    show_full = true;
}

void LCD_ShowServoAction(const char* action, int servo, int angle){
    char line1[32], line2[17];

    // Hàng 1: Mode
    lcd_put_cur(0,0);
    lcd_print("                ");
    if(action != NULL && strlen(action) > 0){
    snprintf(line1, sizeof(line1), "Mode:%s-%s", mode_str, action);
    } else {
    snprintf(line1, sizeof(line1), "Mode:%s", mode_str);
    }
    lcd_put_cur(0,0);
    lcd_print(line1);

    // Hàng 2: Servo thay đổi
    lcd_put_cur(1,0);
    lcd_print("                ");
    if(servo > 0){
        snprintf(line2, sizeof(line2), "S%d:%03d deg", servo, angle);
        lcd_put_cur(1,0);
        lcd_print(line2);
    }

    idle_counter = 0;
    show_full = false;
}

// ---------------- Servo ----------------
void Servo_MoveSmooth(int ch, int target_angle){
    if(target_angle < 0) target_angle = 0;
    if(target_angle > 180) target_angle = 180;

    int start = current_angle[ch];
    if (target_angle > start){
        for (int a = start; a<= target_angle; a++){
            PWM_SetServoAngle(ch, a);
            delay_ms(20);
        }
    } else {
        for (int a = start; a>= target_angle; a--){
            PWM_SetServoAngle(ch, a);
            delay_ms(20);
        }
    }
    current_angle[ch] = target_angle;
}

void AutoGrab(void){
    static uint8_t isGrabbing = 0;
    if(isGrabbing) return;  // tránh chạy liên tục
    float distance = SRF05_GetDistance();  // đo khoảng cách

    if(distance <= 10.0f){  // kích hoạt gắp
        isGrabbing = 1;

        // --- Vị trí B ---
        Servo_MoveSmooth(1, 90);
        Servo_MoveSmooth(2, 50);
        Servo_MoveSmooth(3, 160);
        Servo_MoveSmooth(4, 90);
        delay_ms(1000);

        // --- Đóng kẹp ---
        Servo_MoveSmooth(4, 150);
        delay_ms(500);

        // --- Nâng S2 lên 110 ---
        Servo_MoveSmooth(2, 110);
        delay_ms(500);

        // --- Về vị trí A ---
        Servo_MoveSmooth(1, 180);
        Servo_MoveSmooth(2, 45);
        Servo_MoveSmooth(3, 100);
        Servo_MoveSmooth(4, 150);
        delay_ms(1000);

        // --- Mở kẹp ---
        Servo_MoveSmooth(4, 60);
        delay_ms(500);

        isGrabbing = 0; // hoàn tất chuỗi
    }
}

// ---------------- Handle Commands ----------------
void HandlePadKey(char key){
    int ch = 0;
    int new_angle = 0;
    switch(key){
        case 'a': ch=3; new_angle=current_angle[ch]+STEP_ANGLE; break;
        case 'c': ch=3; new_angle=current_angle[ch]-STEP_ANGLE; break;
        case 'b': ch=1; new_angle=current_angle[ch]+STEP_ANGLE; break;
        case 'd': ch=1; new_angle=current_angle[ch]-STEP_ANGLE; break;
        case 'e': ch=2; new_angle=current_angle[ch]+STEP_ANGLE; break;
        case 'g': ch=2; new_angle=current_angle[ch]-STEP_ANGLE; break;
        case 'f': ch=4; new_angle=current_angle[ch]+STEP_ANGLE; break;
        case 'h': ch=4; new_angle=current_angle[ch]-STEP_ANGLE; break;
        default: return;
    }

    if(new_angle < 0) new_angle = 0;
    if(new_angle > 180) new_angle = 180;

    Servo_MoveSmooth(ch,new_angle);

    char ack[40];
    snprintf(ack,sizeof(ack),"Pad key %c -> Servo %d = %d deg\r\n", key,ch,new_angle);
    UART1_SendString(ack);

    LCD_ShowServoAction("PAD", ch, new_angle);
}

void GoHome(void){
    Servo_MoveSmooth(1, 90);
    Servo_MoveSmooth(2, 45);
    Servo_MoveSmooth(3, 100);
    Servo_MoveSmooth(4, 80);

    UART1_SendString("Go Home\r\n");
    LCD_ShowServoAction("HOME", 0, 0);
}

void ScanSequence(void){
    UART1_SendString("Start Scan...\r\n");
    LCD_ShowServoAction("SCAN", 0, 0);

    for(int a=0; a<=180; a+=5){ Servo_MoveSmooth(1,a); delay_ms(50); }
    for(int a=180; a>=0; a-=5){ Servo_MoveSmooth(1,a); delay_ms(50); }
    Servo_MoveSmooth(1,90);

    for(int a=65; a<=170; a+=5){ Servo_MoveSmooth(3,a); delay_ms(50); }
    for(int a=170; a>=65; a-=5){ Servo_MoveSmooth(3,a); delay_ms(50); }
    Servo_MoveSmooth(3,90);

    for(int a=45; a<=120; a+=5){ Servo_MoveSmooth(2,a); delay_ms(50); }
    for(int a=120; a>=45; a-=5){ Servo_MoveSmooth(2,a); delay_ms(50); }
    Servo_MoveSmooth(2,90);

    UART1_SendString("Scan Done\r\n");
    LCD_ShowServoAction("SCAN", 0, 0);
}

void HandleSliderChar(char c){
    static char servo_id = 0;
    static char number_buffer[4];
    static uint8_t num_idx = 0;

    if(c >= 'A' && c <= 'D'){
        if(servo_id != 0 && num_idx > 0){
            int angle = atoi(number_buffer);
            if(angle < 0) angle = 0;
            if(angle > 180) angle = 180;

            int ch = 0;
            switch(servo_id){
                case 'A': ch = 1; break;
                case 'B': ch = 2; break;
                case 'C': ch = 3; break;
                case 'D': ch = 4; break;
            }

            if(ch){
                Servo_MoveSmooth(ch, angle);
                current_angle[ch] = angle;

                char ack[48];
                snprintf(ack,sizeof(ack),"Servo %c = %d deg\r\n",servo_id,angle);
                UART1_SendString(ack);

                LCD_ShowServoAction("SLIDER", ch, angle);
            }
        }
        servo_id = c;
        num_idx = 0;
        return;
    }

    if(servo_id != 0 && c >= '0' && c <= '9'){
        if(num_idx < 3){
            number_buffer[num_idx++] = c;
            number_buffer[num_idx] = '\0';
        }
        return;
    }

    servo_id = 0;
    num_idx = 0;
}

// ---------------- Main ----------------
int main(void)
{
    SystemClock_HSE_PLL_72MHZ();
    UART1_Init(9600);
    TIM4_Init();
    PWM_Init();
    delay_ms(1000);
    I2C1_Init();
    delay_ms(1000);

    slave_address = 0x27;
    lcd_update_address(slave_address);

    lcd_init();
    delay_ms(100);
    lcd_clear();
    lcd_put_cur(0, 0);
    lcd_print("R Robot4-arm ready");
    lcd_put_cur(1, 0);
    lcd_print("Waiting HC-05...");

    UART1_SendString("HC-05 Ready\r\n");

    bool hc05_connected = false;
    bool auto_mode = false;


    while (1){
        while (UART1_Available()){
            char c = UART1_ReadChar();

            idle_counter = 0;  // reset mỗi khi có thao tác

            if (!hc05_connected ){
                hc05_connected = true;
                lcd_clear();
                lcd_put_cur(0, 0); lcd_print("Welcome To");
                lcd_put_cur(1, 0); lcd_print("Robot 4-arm");
            }
        if(c == 'K'){           // ON → AUTO
                auto_mode = true;
                lcd_clear();
                lcd_put_cur(0,0); lcd_print("Mode: AUTO");
                UART1_SendString("AUTO MODE\r\n");
                continue;
            }
            if(c == 'k'){           // OFF → MANUAL
                auto_mode = false;
                lcd_clear();
                lcd_put_cur(0,0); lcd_print("Mode: MANUAL");
                UART1_SendString("MANUAL MODE\r\n");
                continue;
            }

            // --- AUTO MODE ---
            if(auto_mode){
            	 AutoGrab();   // gọi hàm duy nhất
                delay_ms(200);

                continue;
            }

            // --- MANUAL MODE ---
            if(c == 'H'){ ScanSequence(); continue; }
            if(c == 'G'){ GoHome(); continue; }
            if (c >= 'a' && c <= 'h'){ HandlePadKey(c); continue; }
            HandleSliderChar(c);
        }

        // Nếu sau 7 giây không thao tác, quay về full góc
        if(!show_full && idle_counter++ > ACTION_TIMEOUT){
            LCD_UpdateServos();
            idle_counter = 0;
        }
        delay_ms(1);
    }
}
