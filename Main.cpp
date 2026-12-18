
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include <cmath>

// u1 + u2 + u3 = 1
// x1*u1 + x2*u2 + x3*u3 = x
// y1*u1 + y2*u2 + y3*u3 = y

// u1 + u2 + u3 = 1
// u3 = 1 - u1 - u2


// x1*u1 + x2*u2 + x3*(1 - u1 - u2) = x
// y1*u1 + y2*u2 + y3*(1 - u1 - u2) = y

// x1*u1 + x2*u2 + x3 - x3*u1 - x3*u2 = x
// y1*u1 + y2*u2 + y3 - y3*u1 - y3*u2 = y

// x1*u1 - x3*u1 + x2*u2 - x3*u2 = x - x3
// y1*u1 - y3*u1 + y2*u2 - y3*u2 = y - y3

// u1*(x1 - x3) + u2*(x2 - x3) = (x - x3)       (1)
// u1*(y1 - y3) + u2*(y2 - y3) = (y - y3)

// A = (x1 - x3) (x2 - x3)
//     (y1 - y3) (y2 - y3)

// U = u1
//     u2

// B = (x - x3)
//     (y - y3)

// A*U = B          -  Эквивалент уравнениям (1)

// U = A^{-1}*B

// A^{-1} = adjA/detA
// 
// detA = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3)
// 
// adjA =  (y2 - y3) -(x2 - x3)
//        -(y1 - y3)  (x1 - x3)

// A^{-1} =  (y2 - y3)/detA -(x2 - x3)/detA
//          -(y1 - y3)/detA  (x1 - x3)/detA

// U =  (y2 - y3)/detA*(x - x3) - (x2 - x3)/detA*(y - y3) 
//      (x1 - x3)/detA*(y - y3) - (y1 - y3)/detA*(x - x3)

// u1 = (y2 - y3)/detA*(x - x3) - (x2 - x3)/detA*(y - y3) 
// u2 = (x1 - x3)/detA*(y - y3) - (y1 - y3)/detA*(x - x3)
// u3 = 1 - u1 - u2

int main()
{
    int scale = 4;
    int width = 20*scale;
    int height = 10*scale;
    const float M_PI = 3.1415926535f;
    float angle = 0.0f;

    char frame[200000]; // Буфер для одного кадра 

    for (;;) {
        int pos = 0; // Позиция в буфере
        
        float step = 2 * M_PI / 3.0f; // шаг для каждой вершины
        

       
        float x1 = cosf(angle + step*0)*width*0.5f + width * 0.5f;                                                       
        float y1 = sinf(angle + step * 0)*height*0.5f + height * 0.5f;

                                                               
        float x2 = cosf(angle + step * 1)*width*0.5f + width * 0.5f;                                                        
        float y2 = sinf(angle + step * 1)*height*0.5f + height * 0.5f;

        float x3 = cosf(angle + step * 2)*width*0.5f + width * 0.5f;
        float y3 = sinf(angle + step * 2)*height*0.5f + height * 0.5f;

        int r1 = 255, g1 = 0, b1 = 0; //  вершины градиента 
        int r2 = 0, g2 = 255, b2 = 0;
        int r3 = 0, g3 = 0, b3 = 255;

        pos += sprintf(frame + pos, "\033[H"); // Начинаем кадр с перемещения курсора в начало

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {

                float det = (x1 - x3) * (y2 - y3) - (x2 - x3) * (y1 - y3);
                float u1 = (y2 - y3) * (x - x3) / det - (x2 - x3) * (y - y3) / det;
                float u2 = (x1 - x3) / det * (y - y3) - (y1 - y3) / det * (x - x3);
                float u3 = 1.0f - u1 - u2;

                int r = u1 * r1 + u2 * r2 + u3 * r3; // мешаем цвета
                int g = u1 * g1 + u2 * g2 + u3 * g3;
                int b = u1 * b1 + u2 * b2 + u3 * b3;

                if (0.0f <= u1 && u1 <= 1.0f && 0.0f <= u2 && u2 <= 1.0f && 0.0f <= u3 && u3 <= 1.0f)
                {
                    pos += sprintf(frame + pos, "\033[48;2;%d;%d;%dm ", r, g, b);
                    continue;
                }
                else
                {
                    pos += sprintf(frame + pos, "\033[48;2;12;12;12m ");
                }
            }
            pos += sprintf(frame + pos, "\n");
        }
        // Выводим весь кадр одним вызовом
        printf("%s", frame);
        fflush(stdout);
        angle += 0.001f;
        Sleep(16);
    }
    return 0;
    
}

