#include "dataHandler.cxx"


dataHandler::dataHandler()
{
    fullData = new std::vector<data*>;
    trainingData = new std::vector<data*>;
    testData = new std::vector<data*>;
    validationData = new std::vector<data*>;
}


dataHandler::~dataHandler()
{
    delete fullData;
    delete trainingData;
    delete testData;
    delete validationData;
}

void dataHandler::read_feature_label(std::string path)
{
    std::ifstream* inputFile = new std::ifstream;
    inputFile->open(path, std::ios::binary | std::ios::in);

    uint32_t header[2]; 
    for(int i = 0; i < 2; ++i)
    {
        uint32_t temp;
        inputFile->read(inFile->read(reinterpret_cast<char*>(&temp),sizeof(temp)));
        header[i] = __builtin_bswap32(temp);
    }
    
    uint8_t lab;
    while(inputFile->read(inFile->read(reinterpret_cast<char*>(&lab),sizeof(lab))))
    {
        data* D; 
        D->label = lab;
        fullData->push_back(D);
    }

    delete inputFile;
}

void dataHandler::read_feature_data(std::string path)
{
    std::ifstream* inputFile = new std::ifstream;
    inputFile->open(path, std::ios::binary | std::ios::in);

    uint32_t header[4]; 
    for(int i = 0; i < 4; ++i)
    {
        uint32_t temp;
        inputFile->read(inFile->read(reinterpret_cast<char*>(&temp),sizeof(temp)));
        header[i] = __builtin_bswap32(temp);
    }
    
    size_t vecSize = header[2]*header[3];

    uint8_t fNum;
    for(size_t i = 0; i < fullData.size(); ++i)
    {
        fullData->at(i)->feature_vector->reserve(vecSize);
        for(int j = 0; j < vecSize; ++j)
        {
            inputFile->read(inFile->read(reinterpret_cast<char*>(&fNum),sizeof(fNum)));
            fullData->at(i)->pB(fNum);
        }
    }

    delete inputFile;
    
}


void dataHandler::split_data();

void dataHandler::count_classes(); 

std::vector<data*> dataHandler::getTrainingData();
std::vector<data*> dataHandler::getTestData();
std::vector<data*> dataHandler::getValData();



int main()
{
    dataHandler dH;
    dH.read_feature_label("");
}
