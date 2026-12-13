#pragma once
#include <iostream>
#include "myException.h"

namespace JungYunchae2649114
{
    const int daysInMonth[13]{0,31,28,31,30,31,30,31,31,30,31,30,31};    
    class dayOfYear
    {
    protected:
        int month; 
        int day;  
        void testMonth() 
        {
            if (month < 1 || month > 12)
                throw myException{"Invalid month\n"};
        }
        void testDay()
        {
            if (day < 1 || day > daysInMonth[month])
                throw myException{"Invalid month\n"};
        }
        void updateDay()
        {
            int maxDay{daysInMonth[month]};
            while (day > maxDay)
            {
                day -= maxDay; month += 1;
                if (month > 12) month = 1;
                maxDay = daysInMonth[month];
            }
        }
    public:
        dayOfYear(int m = 1, int d = 1):month{m}, day{d} 
        {
            testMonth();
            testDay();
        }
        virtual ~dayOfYear() {}
        void input(std::istream& is = std::cin)
        {
            std::cout << "Enter month: ";
            is >> month; testMonth();
            std::cout << "Enter day: ";
            is >> day; testDay();
        }
        friend std::istream& operator>>(std::istream& is, dayOfYear& d)
        {
            d.input(is);
            return is;            
        }
        void setMonth(int m) {month = m; testMonth();}
        void setDay(int d) {day = d; testDay();}
        virtual void print(std::ostream& os = std::cout) const
        {
            os.width(2); os.fill('0'); os << month << '/';
            os.width(2); os << day << "\n";
        }
        friend std::ostream& operator<<(std::ostream& os, const dayOfYear& d)
        {
            d.print(os);
            return os;
        }
        int getMonth() const {return month;}
        int getDay() const {return day;}
        //++++++
        dayOfYear& operator++() 
        {
            ++day; updateDay();            
            return *this;
        }
        dayOfYear operator++(int)
        {   
            dayOfYear temp;
            temp = *this;
            ++*this;   
            return temp;
        }
        dayOfYear& operator+=(int d)
        {
            day += d; updateDay();
            return *this;
        }
        friend bool operator==(const dayOfYear& d1, const dayOfYear& d2)
        {
            return d1.month == d2.month && d1.day == d2.day;
        }

        // 1-6. 프렌드함수로 구현되어 있는 이항연산자 +는 날짜계산이 아니라 있는 그대로를 더했는데 이를 삭제하고 멤버함수로 이항연산자 +를 구현해봅시다. 
        // 매개변수는 int, 1-5에서 구현한 복합할당연산자+=와 this를 이용하세요. 
        dayOfYear operator+(int a)
        {
            *this += a;
            return *this;
        }
    };

}