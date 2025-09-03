#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cctype>  // For ispunct and tolower

struct WordStruct {
    std::string word;
    float value;
};

// Loads sentiment words from file into lists: full list, positive (>1.5), and negative (<-1.5).
int readFile(std::vector<WordStruct>& wordList, std::vector<WordStruct>& posList, std::vector<WordStruct>& negList) {
    std::ifstream inFile("sentiment.txt");
    if (!inFile.is_open()) {
        std::cerr << "Error: Cannot open sentiment.txt" << std::endl;
        return -1;
    }
    WordStruct tempWord;
    std::string line, token;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::vector<std::string> row;
        while (std::getline(ss, token, ',')) {
            row.push_back(token);
        }
        if (row.size() == 2) {
            tempWord.word = row[0];
            tempWord.value = std::stof(row[1]);
            wordList.push_back(tempWord);
            if (tempWord.value > 1.5f) {
                posList.push_back(tempWord);
            } else if (tempWord.value < -1.5f) {
                negList.push_back(tempWord);
            }
        }
    }
    inFile.close();
    return 0;
}

// Calculates the total sentiment value for a list of review words.
float calculateSentiment(const std::vector<WordStruct>& reviewList) {
    float sentimentValue = 0.0f;
    for (const auto& word : reviewList) {
        sentimentValue += word.value;
    }
    return sentimentValue;
}

// Processes review files (review1.txt to review8.txt), formats lines to 80 chars, splits into words (punctuation as separate tokens), matches sentiments from wordList.
void readReviews(const std::vector<WordStruct>& wordList, std::vector<std::vector<WordStruct>>& revStructVec, std::vector<std::vector<std::string>>& revWordVec) {
    for (int i = 1; i <= 8; ++i) {
        std::string fileName = "review" + std::to_string(i) + ".txt";
        std::ifstream inFile(fileName);
        if (!inFile.is_open()) {
            std::cerr << "Error: Cannot open " << fileName << std::endl;
            continue;
        }

        std::vector<std::string> reviewWords;
        std::vector<WordStruct> reviewList;
        std::string line;
        while (std::getline(inFile, line)) {
            // Format line to max 80 characters.
            std::string formattedLine = line.substr(0, 80);

            // Split into words, treating punctuation as separate tokens.
            std::stringstream ss(formattedLine);
            std::string word;
            while (ss >> word) {
                std::string cleanWord;
                std::string punct;
                for (char c : word) {
                    if (std::ispunct(c)) {
                        punct += c;
                    } else {
                        cleanWord += std::tolower(c);
                    }
                }
                if (!cleanWord.empty()) {
                    reviewWords.push_back(cleanWord);
                }
                if (!punct.empty()) {
                    reviewWords.push_back(punct);
                }
            }
        }
        inFile.close();

        // Create WordStruct for each review word, initially with value 0.
        for (const auto& w : reviewWords) {
            if (!std::ispunct(w[0])) {
                WordStruct reviewStruct;
                reviewStruct.word = w;
                reviewStruct.value = 0.0f;
                reviewList.push_back(reviewStruct);
            }
        }

        // Assign sentiment values from wordList (linear search).
        for (auto& reviewWord : reviewList) {
            for (const auto& dictWord : wordList) {
                if (reviewWord.word == dictWord.word) {
                    reviewWord.value = dictWord.value;
                    break;
                }
            }
        }

        // Store for later use.
        revWordVec[i - 1] = reviewWords;
        revStructVec[i - 1] = reviewList;
    }
}

// Prints formatted reviews and original sentiment scores to console (can be redirected to file if needed).
void PrintToFile(const std::vector<std::vector<std::string>>& revWordVec, const std::vector<std::vector<WordStruct>>& revStructVec) {
    for (size_t i = 0; i < revWordVec.size(); ++i) {
        if (revWordVec[i].empty()) continue;

        std::cout << "PROCESSING FILE: review" << (i + 1) << ".txt" << std::endl;
        std::cout << "FORMATTED REVIEW:" << std::endl;
        for (size_t j = 0; j < revWordVec[i].size(); ++j) {
            std::cout << revWordVec[i][j];
            if (j + 1 < revWordVec[i].size() && !std::ispunct(revWordVec[i][j + 1][0])) {
                std::cout << " ";
            }
        }
        std::cout << std::endl;
        std::cout << "ORIGINAL SENTIMENT: " << calculateSentiment(revStructVec[i]) << std::endl;
        std::cout << std::endl;
    }
}

int main() {
    std::vector<WordStruct> wordList, posList, negList;
    if (readFile(wordList, posList, negList) != 0) {
        return 1;
    }

    std::vector<std::vector<std::string>> revWordVec(8);
    std::vector<std::vector<WordStruct>> revStructVec(8);
    readReviews(wordList, revStructVec, revWordVec);
    PrintToFile(revWordVec, revStructVec);
    return 0;
}