#include "../../MyTinySTL/map.h"
#include "../../MyTinySTL/vector.h"
#include "test.h"

int main()
{
    std::cout << "[===============================================================]" << std::endl;
    std::cout << "[------------------ Run container test : map -------------------]" << std::endl;
    std::cout << "[-------------------------- API test ---------------------------]" << std::endl;

    mystl::vector<PAIR> v;
    for (int i = 0; i < 5; ++i)
        v.push_back(PAIR(i,i));

    mystl::map<int,int> m1;
    mystl::map<int,int,mystl::greater<int>> m2;
    mystl::map<int,int> m3(v.begin(),v.end());
    mystl::map<int,int> m4(v.begin(),v.end());
    mystl::map<int,int> m5(m3);
    mystl::map<int,int> m6(std::move(m3));
    mystl::map<int,int> m7;
    m7 = m4;
    mystl::map<int,int> m8;
    m8 = mystl::move(m4);
    mystl::map<int,int> m9{PAIR(1,1),PAIR(3,2),PAIR(2,3)};
    mystl::map<int,int> m10;
    m10 = {PAIR(1,1),PAIR(3,2),PAIR(2,3)};

    for (int i = 5; i >0 ; --i)
    {
        MAP_FUN_AFTER(m1,m1.emplace(i,i));
    }


#if PERFORMANCE_TEST_ON
    std::cout << "[--------------------- Performance Testing ---------------------]" << std::endl;
  std::cout << "|---------------------|-------------|-------------|-------------|" << std::endl;
  std::cout << "|       emplace       |";
#if LARGER_TEST_DATA_ON
  MAP_EMPLACE_TEST(map, SCALE_L(LEN1), SCALE_L(LEN2), SCALE_L(LEN3));
#else
  MAP_EMPLACE_TEST(map, SCALE_M(LEN1), SCALE_M(LEN2), SCALE_M(LEN3));
#endif
  std::cout << std::endl;
  std::cout << "|---------------------|-------------|-------------|-------------|" << std::endl;
  PASSED;
#endif
    std::cout << "[------------------ End container test : map -------------------]" << std::endl;
}