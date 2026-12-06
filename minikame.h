#ifndef MINIKAME_H
#define MINIKAME_H

#include <Arduino.h>

class MiniKame {
public:
    void init();
    void setServo(int id, float degrees);
    void home();
    
    void walk(float steps, int T);
    void turnL(float steps, int T);
    void turnR(float steps, int T);
    
    void turnL_About(int T);
    void turnR_About(int T);
    
    void jump();
    void dance(float steps, int T);

private:
    int board_pins[8];
    int trim[8];
};

#endif