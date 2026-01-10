#pragma once
#include "data.hpp"
#include <fstream>
#include <map>
#include <unordered_set>
#include <memory>
#include <random>

class dataHandler
{
    private:
        std::vector<std::unique_ptr<data>> fullData;
        std::vector<data*> testData;
        std::vector<data*> trainingData;
        std::vector<data*> validationData;

        int num_classes;
        int feature_vector_size;

        std::map<uint8_t, int> class_map;

        const double trainRatio = 0.75; //to Train
        const double testRatio = 0.2; //final judgement
        const double validationRatio = 0.05; //to improve model

    public:
        dataHandler();
        ~dataHandler();

        void read_feature_data(std::string path);
        void read_feature_label(std::string path);
        
        void split_data();

        void count_classes();
        uint32_t convert_littleEnd(const unsigned char* bytes); 

        std::vector<data*> getTrainingData();
        std::vector<data*> getTestData();
        std::vector<data*> getValData();

};


