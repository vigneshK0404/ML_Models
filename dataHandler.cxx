#include "dataHandler.cxx"

// Source - https://stackoverflow.com/a
// Posted by GManNickG, modified by community. See post 'Timeline' for change history
// Retrieved 2026-01-10, License - CC BY-SA 4.0

bool is_empty(std::ifstream& pFile)
{
    return pFIle.tellg() == 0 && pFile.peek() == std::ifstream::traits_type::eof();
}


dataHandler::dataHandler(){}


dataHandler::~dataHandler(){}

void dataHandler::read_feature_data(std::string path)
{
    std::ifstream inputFile(path, std::ios::binary);

    bool empty = is_empty(inputFile);    
    if(!inputFile || empty)
    {
        std::cerr << "File Not Found or File Empty" << std::endl;
        return 1;
    }

    uint32_t header[4];
    uint32_t temp;

    for(int i = 0; i < 4; ++i)
    {
        inFile.read(reinterpret_cast<char*>(&temp),sizeof(temp));
        header[i] = __builtin_bswap32(temp);
    }
    
    size_t vecSize = header[2]*header[3];
    uint8_t fNum;

    for(size_t i = 0; i < header[1]; ++i)
    {
        std::vector<uint8_t> tmpVec;
        tmpVec.reserve(vecSize);

        int count = 0;

        while(inputFile.read(reinterpret_cast<char*>(&fNum),sizeof(fNum)) && count < vecSize)
        {
            tmpVec.push_back(fNum);
            count++;
        }

        if(count == vecSize){
             data D;
             D.set_feature_vector(tmpVec);
             fullData.emplace_back(D);
             std::cout << "Successful Featuring" << std::endl;
        }
        else{
            std::cout << "Not enough Features, Failure" << std::endl;
        }
        
    }    
}



void dataHandler::read_feature_label(std::string path)
{
    std::ifstream inputFile;
    inputFile.open(path, std::ios::binary);

    bool empty = is_empty(inputFile);    
    if(!inputFile || empty)
    {
        std::cerr << "File Not Found or File Empty" << std::endl;
        return 1;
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
    while(inFile->read(reinterpret_cast<char*>(&lab),sizeof(lab)) && count < header[1])
    {
        fullData.at(i).set_label(lab);
    }

    if(count == header[1]){
        std::cout << "Successful Labeling" << std::endl;
    }
    else{
        std::cout << "Not enough Labels, Failure" << std::endl;
    }
}

void dataHandler::split_data();

void dataHandler::count_classes(); 

std::vector<data> dataHandler::getTrainingData();
std::vector<data> dataHandler::getTestData();
std::vector<data> dataHandler::getValData();



int main()
{
    dataHandler dH;
    dH.read_feature_label("");
}
