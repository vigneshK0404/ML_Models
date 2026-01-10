#include "data.hpp"

data::data(std::vector<uint8_t>&& v)
{
    feature_vector = std::move(v);
}

void data::set_feature_vector(std::vector<uint8_t>&& v)
{
    feature_vector = std::move(v);
}

void data::pB(uint8_t val)
{
    feature_vector.push_back(val);
}

std::vector<uint8_t> data::get_feature_vector()
{
    return feature_vector;
}

int data::getsize_feature_vector()
{
    return feature_vector.size();
} 

void data::set_label(uint8_t lab)
{
    label = lab;
}

uint8_t data::get_label()
{
    return label;
}
       
void data::set_enum_label(int elab)
{
    enum_label = elab;
}

int data::get_enum_label()
{
    return enum_label;
}

