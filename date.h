#pragma once
#include "dayOfYear.h"
#include "myException.h"

namespace JungYunchae2649114
{
    class date : public dayOfYear
    {
        int year;
        void testYear() 
        { if(year<0) throw myException{"Invalid year\n"}; }
    public:
        date(int y=2000, int m=1, int d=1) : dayOfYear(m, d), year{y} {testYear();}
        int getYear() const {return year;}
        void setYear(int y) {year = y; testYear();}

        void print(std::ostream& os = std::cout) const override
        {
            os.width(4); os.fill('0'); os << year<<'/';
            dayOfYear::print(os);
        }

        friend std::ostream& operator<<(std::ostream& os, const date& d)
        {
            d.print(os);
            return os;
        }

        friend std::istream& operator>>(std::istream& is, date& d)
        {
            std::cout << "Enter year: "; is >> d.year; d.testYear();
            d.input(is); //static_cast 필요 없이 그냥 dayOfYear 함수 호출 가능
            return is;
        }
    };
}