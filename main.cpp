#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <unordered_set>
#include <ranges>
#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;

struct FileInfo{
    fs::path path;
    std::uintmax_t size;
    std::string extension;
};

void collectFiles(const fs::path& dir, std::vector<FileInfo>& files) {
    for (const auto& entry : fs::recursive_directory_iterator(dir)) {
        if (!entry.is_regular_file()) {
            continue;
        }
        FileInfo info;
        info.path = entry.path();
        info.size = entry.file_size();
        info.extension = entry.path().extension().string();
        std::ranges::transform(info.extension, info.extension.begin(), [](unsigned char c){
            return std::tolower(c); 
        });
        files.push_back(std::move(info));
    }
}
template<typename Range>
void printFiles(const Range& fileRange){
    for (const auto& f : fileRange) {
        std::cout << f.path << " (" << f.size << " bytes)" << std::endl;
    }      
}
        
int main() {
    
    std::vector<FileInfo> files;

    std::string path;
    std::cout << "Ведіть шлях до каталога: ";
    std::getline(std::cin, path);

    try{
        collectFiles(path, files);
    }
    catch(const fs::filesystem_error& e){
        std::cerr << "Filesystem error: " << e.what() << std::endl;
        return 1;
    }
    while(true){
        std::cout << "\nМеню фільтрування файлів: \n";
        std::cout << "1. Текстові файли (.txt)\n";
        std::cout << "2. Зображення (.jpg, .png, .jpeg, .bmp)\n";    
        std::cout << "3. Великі файлі (> 1Гб)\n";
        std::cout << "0. Вийти\n";
        std::cout << "Вибір: ";
        
        int choice;
        std::cin >> choice;
        if(choice == 0){
            break;
        }        
        switch(choice){
            case 1:{
                std::vector<FileInfo> textFiles;
                for(const auto& f : files){
                    if(f.extension == ".txt"){
                        textFiles.push_back(f);
                    }
                }
                printFiles(textFiles);           
                break;               
            }
            case 2:{
                std::unordered_set<std::string> exts = {".jpg", ".png", ".jpeg", ".bmp"};
                std::vector<FileInfo> imageFiles;
                for(const auto& f : files){
                    if(exts.find(f.extension) != exts.end()){
                        imageFiles.push_back(f);
                    }
                }
                printFiles(imageFiles);           
                break;
            }
            case 3:{
                constexpr std::uintmax_t GB = 1024ull * 1024 * 1024;
                std::vector<FileInfo> largeFiles;
                for(const auto& f : files){
                    if(f.size > GB){
                        largeFiles.push_back(f);
                    }
                }
                printFiles(largeFiles);
                break;  
            }
            default:
                std::cout << "Невірний вибір, спробуйте ще раз.\n";
        }

    }
    return 0;
}   