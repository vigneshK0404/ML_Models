#include "dataHandler.hpp"

// Source - https://stackoverflow.com/a
// Posted by GManNickG, modified by community. See post 'Timeline' for change history
// Retrieved 2026-01-10, License - CC BY-SA 4.0

bool is_empty(std::ifstream& pFile)
{
    return pFile.tellg() == 0 && pFile.peek() == std::ifstream::traits_type::eof();
}


dataHandler::dataHandler(){}


dataHandler::~dataHandler(){}

void dataHandler::read_feature_data(std::string path)
{
    std::ifstream inFile(path, std::ios::binary);

    bool empty = is_empty(inFile);    
    if(!inFile || empty)
    {
        std::cerr << "File Not Found or File Empty" << std::endl;
        return;
    }

    uint32_t header[4];
    uint32_t temp;

    for(int i = 0; i < 4; ++i)
    {
        inFile.read(reinterpret_cast<char*>(&temp),sizeof(temp));
        header[i] = __builtin_bswap32(temp);

        //std::cout << header[i] << "\n";
    }
    
    size_t vecSize = header[2]*header[3];
    uint8_t fNum;

    //std::cout << inFile.tellg() << "\n";




    for(size_t i = 0; i < header[1]; ++i)
    {
        std::vector<uint8_t> tmpVec;
        tmpVec.reserve(vecSize);

        int count = 0;
        while(count < vecSize && inFile.read(reinterpret_cast<char*>(&fNum),sizeof(fNum)))
        {
            tmpVec.push_back(fNum);
            count++;
        }

       //std::cout <<  i << " x " << count << " = " << inFile.tellg() << "\n";

        if(count == vecSize){
             fullData.emplace_back(std::make_unique<data>(std::move(tmpVec)));
         }else{
            //std::cout << inFile.tellg() << "\n";
            std::cout << "Not enough Features, Failure: " << count << " " << i <<"\n";
        }
        
    }

    std::cout << "Successful Featuring" << std::endl;

}



void dataHandler::read_feature_label(std::string path)
{
    std::ifstream inFile;
    inFile.open(path, std::ios::binary);

    bool empty = is_empty(inFile);    
    if(!inFile || empty)
    {
        std::cerr << "File Not Found or File Empty" << std::endl;
        return;
    }

    uint32_t header[2];
    uint32_t temp;
    for(int i = 0; i < 2; ++i)
    {
        inFile.read(reinterpret_cast<char*>(&temp),sizeof(temp));
        header[i] = __builtin_bswap32(temp);
    }
    
    uint8_t lab;
    int count = 0;
    while(inFile.read(reinterpret_cast<char*>(&lab),sizeof(lab)) && count < header[1])
    {
        fullData.at(count)->set_label(lab);
        count++;
    }

    if(count == header[1]){
        std::cout << "Successful Labeling" << std::endl;
    }
    else{
        std::cout << "Not enough Labels, Failure" << std::endl;
    }
}

void split_helper(std::unordered_set<size_t>& used_idx, std::vector<data*>& specVec, std::vector<std::unique_ptr<data>>& fullVec, size_t specSize, size_t fullSize )
{
    specVec.reserve(specSize);
    int count = 0;

    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, fullSize - 1);
    
    while(count < specSize)
    {
        size_t rand_idx = dist(gen);
        if(used_idx.find(rand_idx) == used_idx.end())
        {
            specVec.push_back(fullVec[rand_idx].get());
            used_idx.insert(rand_idx);
            count++;
        }

    }
    
}

void dataHandler::split_data()
{
    std::unordered_set<size_t> used_idx;
    size_t fullSize = fullData.size();
    size_t train_size = trainRatio * fullSize;
    size_t val_size = validationRatio * fullSize;
    size_t test_size = testRatio * fullSize;

    split_helper(used_idx,testData,fullData,test_size,fullSize);
    split_helper(used_idx,trainingData,fullData,train_size,fullSize);
    split_helper(used_idx,validationData,fullData,val_size,fullSize);

    std::cout << "Training: " << trainingData.size() << "\n";
    std::cout << "Testing: " << testData.size() << "\n";
    std::cout << "Validation: " << validationData.size() << "\n";

}

void dataHandler::count_classes()
{
    int count = 0;
    for(unsigned i = 0; i < fullData.size(); ++i)
    {
        uint8_t tmpLab = fullData.at(i)->get_label();
        if(class_map.find(tmpLab) == class_map.end())
        {
            class_map[tmpLab] = count;
            fullData.at(i)->set_enum_label(count);
            count++;
        }
    }
    num_classes = count;
    std::cout << "Successfully extracted " << num_classes << " unique features\n";
} 

std::vector<data*> dataHandler::getTrainingData()
{
    return trainingData;
}
std::vector<data*> dataHandler::getTestData()
{
    return testData;
}
std::vector<data*> dataHandler::getValData()
{
    return validationData;
}


/*
int main()
{

  dataHandler* dH = new dataHandler();
  std::string featurePath = "mnist-dataset/train-images.idx3-ubyte-file";
  std::string labelPath = "mnist-dataset/train-labels.idx1-ubyte-file";
  dH->read_feature_data(featurePath);
  dH->read_feature_label(labelPath);
  dH->split_data();
  dH->count_classes();

  delete dH;
  return 0;
}
*/
