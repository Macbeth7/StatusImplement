// StatusImplement.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>
#include <string>

using std::string;

int status[4] = { 0, 0, 0, 0 };
int HP_Potion_Count = 0;
int MP_Potion_Count = 0;

enum Status
{
    HP = 0,//Health Point 체력
    MP = 1,//Macgic Point 
    AP = 2,//Attack Point 공격력
    DP = 3,//Defense Point 방어력
};

string Return_StatusName(Status status) {
    switch (status)
    {
        case 0:
            return "HP";
        case 1:
            return "MP";
        case 2:
            return "AP";
        case 3:
            return "DP";
        default:
            return "None";
    }
    return 0;
}


void setPotion(int count, int* p_HPPotion, int* p_MPPotion) {
    *p_HPPotion = count;
    *p_MPPotion = count;
}

void Use_Potion(Status StatusType, int* StatusToChange, int* PotionCount) {
    string Status_Name = Return_StatusName(StatusType);

    if (*PotionCount > 0)
    {
        *PotionCount -= 1;

        *StatusToChange += 20;

        std::cout << "*" << Status_Name << "가 20 회복되었습니다. 포션이 1개가 차감됩니다.\n";
        std::cout << "현재 " << Status_Name << " : " << *StatusToChange << std::endl;
        std::cout << "남은 포션 수 :  " << *PotionCount << std::endl;
    }
    else {
        std::cout << "포션이 부족합니다.\n";
    }
}

void Use_HP_Potion() {
    Use_Potion(Status::HP, &status[HP], &HP_Potion_Count);
}

void Use_MP_Potion() {
    Use_Potion(Status::MP, &status[MP], &MP_Potion_Count);
}

void DoubleStatus(Status StatusType, int* StatusToChange) {
    string Status_Name = Return_StatusName(StatusType);

    __int64 Value = static_cast<__int64>(*StatusToChange) * 2;

    if (Value > INT32_MAX)
    {
        *StatusToChange = INT32_MAX;
    }
    else
    {
        *StatusToChange *= 2;
    }

    std::cout << "*" << Status_Name << "가 2배로 증가되었습니다.\n";
    std::cout<< "현재 " << Status_Name << " : " << *StatusToChange << std::endl;
}

void DoubleHP_Point() {
    DoubleStatus(Status::HP, &status[HP]);
}

void DoubleMP_Point() {
    DoubleStatus(Status::MP, &status[MP]);
}

void UseSkill() {
    if (status[MP] >= 50)
    {
        status[MP] -= 50;
        std::cout << "* 스킬을 사용하여 MP가 50 소모되었습니다.\n";
        std::cout << "현재 MP : " << status[MP] << std::endl;
    }
    else
    {
        std::cout << "스킬 사용이 불가합니다.\n";
    }
}

void UseUltraSkill()
{
    status[MP] /= 2;
    std::cout << "* 스킬을 사용하여 MP가 50% 소모되었습니다.\n";
    std::cout << "현재 MP : " << status[MP] << std::endl;
}

int main()
{
    std::cout << "Hello World!\n";

    setPotion(5, &HP_Potion_Count, &MP_Potion_Count);

    while (status[HP] <= 50 || status[MP] <= 50)
    {
        std::cout << "HP와 MP를 입력해주세요 : ";
        std::cin >> status[HP] >> status[MP];
        
        if (std::cin.fail())
        {
            std::cin.ignore(INT_MAX, '\n');
            std::cin.clear();
            rewind(stdin);
        }
        else if (status[HP] <= 50 || status[MP] <= 50)
        {
            std::cout << "HP나 MP의 값이 너무 작습니다.다시 입력해주세요.\n";
        }
    }

    while (status[AP] <= 0 || status[DP] <= 0)
    {
        std::cout << "공격력과 방어력을 입력해주세요 : ";
        std::cin >> status[AP] >> status[DP];

        if (std::cin.fail())
        {
            std::cin.ignore(INT_MAX, '\n');
            std::cin.clear();
            rewind(stdin);
        }
        else if (status[AP] <= 0 || status[DP] <= 0)
        {
            std::cout << "공격력이나 방어력의 값이 너무 작습니다.다시 입력해주세요.\n";
        }
    }

    int Input_number = 0;

    while (Input_number != 7)
    {
        if (std::cin.fail())
        {
            std::cin.ignore(INT_MAX, '\n');
            std::cin.clear();
        }
        rewind(stdin);

        std::cout << "<스탯 관리 시스템>.\n";
        std::cout << "1. HP 회복\n";
        std::cout << "2. MP 회복\n";
        std::cout << "3. HP 강화\n";
        std::cout << "4. MP 강화\n";
        std::cout << "5. 공격 스킬 사용\n";
        std::cout << "6. 필살기 사용\n";
        std::cout << "7. 나가기\n";

        std::cout << "번호를 선택해주세요: ";
        std::cin >> Input_number;

        if (std::cin.fail())
        {
            std::cin.ignore(INT_MAX, '\n');
            std::cin.clear();
            rewind(stdin);
        }

        switch (Input_number)
        {
            case 1:
                Use_HP_Potion();
                break;
            case 2:
                Use_MP_Potion();
                break;
            case 3:
                DoubleHP_Point();
                break;
            case 4:
                DoubleMP_Point();
                break;
            case 5:
                UseSkill();
                break;
            case 6:
                UseUltraSkill();
                break;
            case 7:
                std::cout << "프로그램을 종료합니다.\n";
                break;
        }
    }

    return 0;
}

// 프로그램 실행: <Ctrl+F5> 또는 [디버그] > [디버깅하지 않고 시작] 메뉴
// 프로그램 디버그: <F5> 키 또는 [디버그] > [디버깅 시작] 메뉴



// 시작을 위한 팁: 
//   1. [솔루션 탐색기] 창을 사용하여 파일을 추가/관리합니다.
//   2. [팀 탐색기] 창을 사용하여 소스 제어에 연결합니다.
//   3. [출력] 창을 사용하여 빌드 출력 및 기타 메시지를 확인합니다.
//   4. [오류 목록] 창을 사용하여 오류를 봅니다.
//   5. [프로젝트] > [새 항목 추가]로 이동하여 새 코드 파일을 만들거나, [프로젝트] > [기존 항목 추가]로 이동하여 기존 코드 파일을 프로젝트에 추가합니다.
//   6. 나중에 이 프로젝트를 다시 열려면 [파일] > [열기] > [프로젝트]로 이동하고 .sln 파일을 선택합니다.
