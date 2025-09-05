#include "tcrt5000.h"

/// ????,XXX,???X???(?1,?-1,?0),???X???,???X???????

tcrt5000_Sign Front_Sign;
tcrt5000_Sign Left_Sign;
tcrt5000_Sign Right_Sign;

tcrt5000_Sign Front_Sign = {
    .Flag = 0,
    .dir = 0,
    .degree = 0,
};

tcrt5000_Sign Left_Sign = {
    .Flag = 0,
    .dir = 0,
    .degree = 0,
};

tcrt5000_Sign Right_Sign = {
    .Flag = 0,
    .dir = 0,
    .degree = 0,
};

/// @brief ??????????
/// @param tcrt ??????tcrt5000_Sign???
void is_InSign(tcrt5000_Sign *tcrt)
{
    uint16_t GPIO = HAL_GPIO_ReadPin(Front_Port_List[Front_3], Front_Pin_List[Front_3]);
    /// ??????
    if (GPIO == GPIO_PIN_SET)
    {
        tcrt->Flag = 1;
    }
    else
    /// ??????
    {
        tcrt->Flag = 0;
    }
}

void Front_Check_New(tcrt5000_Sign *tcrt)
{
    uint8_t Sign1, Sign2, Sign3, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Front_Port_List[Front_1], Front_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Front_Port_List[Front_2], Front_Pin_List[Front_2]);
    Sign3 = HAL_GPIO_ReadPin(Front_Port_List[Front_3], Front_Pin_List[Front_3]);
    Sign4 = HAL_GPIO_ReadPin(Front_Port_List[Front_4], Front_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Front_Port_List[Front_5], Front_Pin_List[Front_5]);
    is_InSign(tcrt);
    // ???????
    if (Sign1 == GPIO_PIN_SET)
    {
        if (Sign2 == GPIO_PIN_SET)
        {
            if (Sign3 == GPIO_PIN_SET)
            {

                tcrt->degree = 0;
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 1;
                }
                else if (Sign5 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
                else
                {
                    tcrt->degree = 1;
                }
            }
        }
        else
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
        }
    }
    else
    {
        if (Sign2 == GPIO_PIN_SET)
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
                else
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
                else
                {
                    tcrt->degree = 1;
                }
            }
        }
        else
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
            else
            {
                tcrt->degree = 1;
            }
        }
    }
}

void Front_Check(tcrt5000_Sign *tcrt)
{
    uint8_t Sign1, Sign2, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Front_Port_List[Front_1], Front_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Front_Port_List[Front_2], Front_Pin_List[Front_2]);
    Sign4 = HAL_GPIO_ReadPin(Front_Port_List[Front_4], Front_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Front_Port_List[Front_5], Front_Pin_List[Front_5]);
    is_InSign(tcrt);
    // ???????
    if (tcrt->Flag == 1)
    {
        if (Sign1 == GPIO_PIN_SET)
        {
            tcrt->dir = 1;
            if (Sign2 == GPIO_PIN_RESET)
            {
                tcrt->degree = 3;
            }
            else if (Sign4 == GPIO_PIN_RESET)
            {
                tcrt->degree = 2;
            }
            else if (Sign5 == GPIO_PIN_RESET)
            {
                tcrt->degree = 1;
            }
            else
            {
                tcrt->degree = 0; // ??
            }
        }
        else if (Sign5 == GPIO_PIN_SET)
        {
            tcrt->dir = -1;
            if (Sign4 == GPIO_PIN_RESET)
            {
                tcrt->degree = 3;
            }
            else if (Sign2 == GPIO_PIN_RESET)
            {
                tcrt->degree = 2;
            }
            else if (Sign1 == GPIO_PIN_RESET)
            {
                tcrt->degree = 1;
            }
            else
            {
                tcrt->degree = 0; // ??
            }
        }
        else
        {
            tcrt->dir = 0;
        }
    }
    tcrt->Flag = 0;
}

void Left_Check_Read(tcrt5000_Sign *tcrt)
{
    uint8_t Sign1, Sign2, Sign3, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Left_Port_List[Front_1], Left_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Left_Port_List[Front_2], Left_Pin_List[Front_2]);
    Sign3 = HAL_GPIO_ReadPin(Left_Port_List[Front_3], Left_Pin_List[Front_3]);
    Sign4 = HAL_GPIO_ReadPin(Left_Port_List[Front_4], Left_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Left_Port_List[Front_5], Left_Pin_List[Front_5]);
    tcrt->degree = Sign1+Sign2+Sign3+Sign4+Sign5;
}

void Right_Check_Read(tcrt5000_Sign *tcrt)
{
    uint8_t Sign1, Sign2, Sign3, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Right_Port_List[Front_1], Right_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Right_Port_List[Front_2], Right_Pin_List[Front_2]);
    Sign3 = HAL_GPIO_ReadPin(Right_Port_List[Front_3], Right_Pin_List[Front_3]);
    Sign4 = HAL_GPIO_ReadPin(Right_Port_List[Front_4], Right_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Right_Port_List[Front_5], Right_Pin_List[Front_5]);
    tcrt->degree = Sign1+Sign2+Sign3+Sign4+Sign5;
}

void Left_Check_New(tcrt5000_Sign *tcrt)
{
    uint8_t Sign1, Sign2, Sign3, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Left_Port_List[Front_1], Left_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Left_Port_List[Front_2], Left_Pin_List[Front_2]);
    Sign3 = HAL_GPIO_ReadPin(Left_Port_List[Front_3], Left_Pin_List[Front_3]);
    Sign4 = HAL_GPIO_ReadPin(Left_Port_List[Front_4], Left_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Left_Port_List[Front_5], Left_Pin_List[Front_5]);
    is_InSign(tcrt);
    // ???????
    if (Sign1 == GPIO_PIN_SET)
    {
        if (Sign2 == GPIO_PIN_SET)
        {
            if (Sign3 == GPIO_PIN_SET)
            {

                tcrt->degree = 0;
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 1;
                }
                else if (Sign5 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
                else
                {
                    tcrt->degree = 1;
                }
            }
        }
        else
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
        }
    }
    else
    {
        if (Sign2 == GPIO_PIN_SET)
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
                else
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
                else
                {
                    tcrt->degree = 1;
                }
            }
        }
        else
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
            else
            {
                tcrt->degree = 1;
            }
        }
    }
}

void Left_Check(tcrt5000_Sign *tcrt)
{
    uint8_t Sign1, Sign2, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Left_Port_List[Front_1], Left_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Left_Port_List[Front_2], Left_Pin_List[Front_2]);
    Sign4 = HAL_GPIO_ReadPin(Left_Port_List[Front_4], Left_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Left_Port_List[Front_5], Left_Pin_List[Front_5]);
    is_InSign(tcrt);
    // ???????
    if (tcrt->Flag == 1)
    {
        if (Sign1 == GPIO_PIN_SET)
        {
            tcrt->dir = 1;
            if (Sign2 == GPIO_PIN_RESET)
            {
                tcrt->degree = 3;
            }
            else if (Sign4 == GPIO_PIN_RESET)
            {
                tcrt->degree = 2;
            }
            else if (Sign5 == GPIO_PIN_RESET)
            {
                tcrt->degree = 1;
            }
            else
            {
                tcrt->degree = 0; // ??
            }
        }
        else if (Sign5 == GPIO_PIN_SET)
        {
            tcrt->dir = -1;
            if (Sign4 == GPIO_PIN_RESET)
            {
                tcrt->degree = 3;
            }
            else if (Sign2 == GPIO_PIN_RESET)
            {
                tcrt->degree = 2;
            }
            else if (Sign1 == GPIO_PIN_RESET)
            {
                tcrt->degree = 1;
            }
            else
            {
                tcrt->degree = 0; // ??
            }
        }
        else
        {
            tcrt->dir = 0;
        }
    }
    tcrt->Flag = 0;
}

void Right_Check_New(tcrt5000_Sign *tcrt)
{
    uint8_t Sign1, Sign2, Sign3, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Right_Port_List[Front_1], Right_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Right_Port_List[Front_2], Right_Pin_List[Front_2]);
    Sign3 = HAL_GPIO_ReadPin(Right_Port_List[Front_3], Right_Pin_List[Front_3]);
    Sign4 = HAL_GPIO_ReadPin(Right_Port_List[Front_4], Right_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Right_Port_List[Front_5], Right_Pin_List[Front_5]);
    is_InSign(tcrt);
    // ???????
    if (Sign1 == GPIO_PIN_SET)
    {
        if (Sign2 == GPIO_PIN_SET)
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                tcrt->degree = 0;
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 1;
                }
                else if (Sign5 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
                else
                {
                    tcrt->degree = 1;
                }
            }
        }
        else
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
        }
    }
    else
    {
        if (Sign2 == GPIO_PIN_SET)
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    tcrt->degree = 0;
                }
                else
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
            else
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
                else
                {
                    tcrt->degree = 1;
                }
            }
        }
        else
        {
            if (Sign3 == GPIO_PIN_SET)
            {
                if (Sign4 == GPIO_PIN_SET)
                {
                    if (Sign5 == GPIO_PIN_SET)
                    {
                        tcrt->degree = 0;
                    }
                    else
                    {
                        tcrt->degree = 1;
                    }
                }
            }
            else
            {
                tcrt->degree = 1;
            }
        }
    }
}

void Right_Check(tcrt5000_Sign *tcrt)
{

    uint8_t Sign1, Sign2, Sign4, Sign5;
    Sign1 = HAL_GPIO_ReadPin(Right_Port_List[Front_1], Right_Pin_List[Front_1]);
    Sign2 = HAL_GPIO_ReadPin(Right_Port_List[Front_2], Right_Pin_List[Front_2]);
    Sign4 = HAL_GPIO_ReadPin(Right_Port_List[Front_4], Right_Pin_List[Front_4]);
    Sign5 = HAL_GPIO_ReadPin(Right_Port_List[Front_5], Right_Pin_List[Front_5]);
    is_InSign(tcrt);
    // ???????
    if (tcrt->Flag == 1)
    {
        if (Sign1 == GPIO_PIN_SET)
        {
            tcrt->dir = 1;
            if (Sign2 == GPIO_PIN_RESET)
            {
                tcrt->degree = 3;
            }
            else if (Sign4 == GPIO_PIN_RESET)
            {
                tcrt->degree = 2;
            }
            else if (Sign5 == GPIO_PIN_RESET)
            {
                tcrt->degree = 1;
            }
            else
            {
                tcrt->degree = 0; // ??
            }
        }
        else if (Sign5 == GPIO_PIN_SET)
        {
            tcrt->dir = -1;
            if (Sign4 == GPIO_PIN_RESET)
            {
                tcrt->degree = 3;
            }
            else if (Sign2 == GPIO_PIN_RESET)
            {
                tcrt->degree = 2;
            }
            else if (Sign1 == GPIO_PIN_RESET)
            {
                tcrt->degree = 1;
            }
            else
            {
                tcrt->degree = 0; // ??
            }
        }
        else
        {
            tcrt->dir = 0;
        }
    }
    tcrt->Flag = 0;
}

void ttcrt_clear(tcrt5000_Sign *tcrt)
{
    tcrt->Flag = 0;
    tcrt->degree = 0;
    tcrt->dir = 0;
}
