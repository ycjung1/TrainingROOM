#include "date.h"
#include <memory>
#include <vector>

int main()
{
        using namespace JungYunchae2649114;
try
{
        std::cout << "slicing problem.\n";
        date a{2001, 1, 1}; a.print();
        dayOfYear b{a}; b.print();

        std::cout << "\nslicing problem defeated.(pointer)\n";
        date* p1{&a}; p1->print();
        dayOfYear* p2{p1}; p2->print();
        
        std::cout << "\nslicing problem defeated.(dynamic)\n";
        dayOfYear* p3{ new date{2002, 2, 2} }; p3->print();

        std::cout << "\nslicing problem defeated.(smart pointer)\n";
        std::unique_ptr<dayOfYear> up1{std::make_unique<date>(2003, 3,3)};
        up1->print();

        std::cout << "\nslicing problem.(vector)\n";
        std::vector<dayOfYear> v1;
        v1.push_back(a); v1.push_back(b);
        for (const auto& vi : v1) vi.print();

        std::cout << "\nslicing problem defeated.(vector w pointer)\n";
        std::vector<dayOfYear*> v2;
        v2.push_back(p1); v2.push_back(p2); v2.push_back(p3);
        for (const auto& vi : v2) vi->print();

        std::cout << "\nslicing problem defeated.(vector w smart pointer)\n";
        std::vector<std::unique_ptr<dayOfYear>> v3;
        v3.push_back(std::move(up1)); v3.push_back(std::make_unique<dayOfYear>(4, 4)); 
        for (const auto& vi : v3) vi->print();

        delete p3;
}
        catch (const myException& e)
        {
                std::cerr << e.getMessage();
        }
        return 0;

}