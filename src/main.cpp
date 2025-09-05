#include "mbed.h"
#include "c610.hpp"

BufferedSerial pc(USBTX, USBRX, 115200);
CAN can(PA_11, PA_12, (int)1e6);

C610 c610(can);

int motor_id = 1;
uint16_t current_angle; // 現在の生のエンコーダーの値(0~8191)
long long total_angle = 0; // 
uint16_t last_angle = 0;
int lap_count = 0;

bool is_first_loop = true;

int main () {
    printf("hello world");
    while (1) {
        c610.param_update();
        current_angle = c610.get_angle(motor_id);

        // --- 回転数と総角度を計算するロジック ---
        if (is_first_loop) {
            // 最初のループでは、現在の値をそのまま初期値とする
            last_angle = current_angle;
            is_first_loop = false;
        }

        int16_t diff = current_angle - last_angle;

        // ラップアラウンドの検出
        if (diff < -4096) { // 0→8191の方向
            lap_count++;
        } else if (diff > 4096) { // 8191→0の方向
            lap_count--;
        }

        // 総回転角度
        total_angle += diff;
        last_angle = current_angle;

        printf("current: %d, total: %lld, lap: %d\n", current_angle, total_angle, lap_count);

        ThisThread::sleep_for(2ms);
    }
}

