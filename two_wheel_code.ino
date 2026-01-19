// L9110 모터 제어 수정 예제
const int A_IA = 5;  // L9110 A-IA 핀 (PWM)
const int A_IB = 6;  // L9110 A-IB 핀 (PWM)
const int B_IA = 9;  // L9110 B-IA 핀 (PWM)
const int B_IB = 10; // L9110 B-IB 핀 (PWM)

void setup() {
    pinMode(A_IA, OUTPUT);
    pinMode(A_IB, OUTPUT);
    pinMode(B_IA, OUTPUT);
    pinMode(B_IB, OUTPUT);
    Serial.begin(115200);
    Serial.println("L9110 Motor Control Test Ready");
}

void loop() {
    if (Serial.available() > 0) {
        char c = Serial.read();
        
        if (c == 'f') { // 전진
            analogWrite(A_IA, 128);
            analogWrite(A_IB, 0);
            analogWrite(B_IA, 128);
            analogWrite(B_IB, 0);
        }
        else if (c == 'b') { // 후진 (코드상 B모터 방향 확인 필요)
            analogWrite(A_IA, 0);
            analogWrite(A_IB, 128);
            analogWrite(B_IA, 0); // 기존 코드에서 128이었으나 후진을 위해 0으로 수정 제안
            analogWrite(B_IB, 128);
        }
        else if (c == 's') { // 정지
            analogWrite(A_IA, 0);
            analogWrite(A_IB, 0);
            analogWrite(B_IA, 0);
            analogWrite(B_IB, 0);
        }
        else if (c == 'i') { // 점진적 가속
            for(int speed = 0; speed <= 255; speed += 25) {
                motorForward(speed); // 아래 정의한 함수 호출
                Serial.print("Speed: "); Serial.println(speed);
                delay(500);
            }
        }
    } // Serial.available 종료
} // loop 종료

// 누락되었던 motorForward 함수 정의
void motorForward(int speed) {
    analogWrite(A_IA, speed);
    analogWrite(A_IB, 0);
    analogWrite(B_IA, speed);
    analogWrite(B_IB, 0);
}
