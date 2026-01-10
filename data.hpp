#pragma once
#include <iostream>
#include <vector>
#include <cstdint>

class data
{

    //Contains Data for Singular Image. 
    private:
        std::vector<uint8_t> feature_vector;
        uint8_t label;
        int enum_label;

    public:

        data(std::vector<uint8_t>&&);
        
        void set_feature_vector(std::vector<uint8_t>&&);
        void pB(uint8_t);
        std::vector<uint8_t> get_feature_vector();
        int getsize_feature_vector(); 

        void set_label(uint8_t);
        uint8_t get_label();
        
        void set_enum_label(int);
        int get_enum_label();

};
