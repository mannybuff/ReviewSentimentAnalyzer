#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

struct wordStruct {
    string word;
    float value;
};

int readFile(vector<wordStruct>& wordList, vector<wordStruct>& posList, vector<wordStruct>& negList) {
    ifstream inFile;
    inFile.open("sentiment.txt");
    if (!inFile.is_open()) {
        cout << "Cannot open file\n";
        return -1;
    }
    wordStruct tempWordStruct;
    vector<string> row;
    string tempRec, tempWord;
    getline(inFile, tempRec);
    while (inFile.good()) {
        stringstream inSS(tempRec);
        row.clear();
        while (getline(inSS, tempWord, ',')) {
            row.push_back(tempWord);
        }
        tempWordStruct.word = row[0];
        tempWordStruct.value = stof(row[1]);
        wordList.push_back(tempWordStruct);
        //words have been added to master list
        //high/low value words added to respective lists
        if (tempWordStruct.value > 1.5)
            posList.push_back(tempWordStruct);
        else if (tempWordStruct.value < -1.5)
            negList.push_back(tempWordStruct);
        //get next word from word list doc
        getline(inFile, tempRec);
    }
    inFile.close();
    return 1;
}

// Calculate the total sentiment value of the formatted review.
float calculateSentiment(vector<wordStruct>& reviewList) {
    float sentimentValue = 0.0;
    for (int i = 0; i < reviewList.size(); ++i) {
        sentimentValue += reviewList.at(i).value;
    }
    return sentimentValue;
}

void readReviews(const vector<wordStruct>& wordList, vector<wordStruct>& reviewList, vector <string>& reviewWords, vector<vector<string>>& revWordVec, vector<vector<wordStruct>>& revStructVec) {
    // Loop through the review files.
    for (int i = 1; i <= 8; i++) {
        string fileName = "review" + to_string(i) + ".txt";

        // Open the review file.
        ifstream inFile;
        inFile.open(fileName);

        // Check if the file opened successfully.
        if (!inFile.is_open()) {
            cout << "Cannot open file: " << fileName << endl;
            return;
        }

        // Read the review file line by line.
        string revLine;
        while (getline(inFile, revLine)) {
            // Format the review line to a max of 80 characters.
            string formattedLine = revLine.substr(0, 80);

            // Process the review line into a vector of strings.
            // punctuation is own string element.

            stringstream ss(formattedLine);
            string word;
            int j = 0;
            while (getline(ss, word, ' ')) {
                if (ispunct(word[word.length() - 1])) {
                    reviewWords.push_back(word.substr(0, word.length() - 1));
                    reviewWords.push_back(word);
                    j += 2;
                }
                else {
                    reviewWords.push_back(word);
                    j++;
                }
            }

            // Copy the review to a vector of structures, converting to lowercase and skipping punctuation.

            for (j = 0; j < reviewWords.size(); ++j) {
                if (ispunct(reviewWords.at(j)[0])) {
                  
                }

                else {
                    wordStruct reviewStructure;
                    reviewStructure.word = tolower(reviewWords.at(i)[0]);
                    reviewStructure.value = 0.0;
                    reviewList.push_back(reviewStructure);
                }
            }
            // Assign the formatted review words with the corresponding values from the wordList vector. (linear search)
            for (int k = 0; k < reviewList.size(); ++k) {
                for (int j = 0; j < wordList.size(); ++j) {
                    if (reviewList.at(k).word == wordList.at(j).word) {
                        reviewList.at(k).value = wordList.at(j).value;
                        continue;
                    }
                }
            }
            //copying the string and struct vectors to the vector-vectors for use later
            revWordVec.at(i) = reviewWords;
            revStructVec.at(i) = reviewList;
            //clearing the string and struct vector post-copy
            reviewWords.clear();
            reviewList.clear();
        }

        // Close the review file and increment i.
        inFile.close();
        ++i;
    }

}
// Output the review to the output file.
void PrintToFile(const vector<vector<string>>& revWordVec, vector<vector<wordStruct>>& revStructVec) {
  for (int i = 0; i < revWordVec.size(); i++) {
    cout << "PROCESSING FILE: " << "review" + to_string(i + 1) + ".txt" << endl;
    cout << "FORMATTED REVIEW:" << endl;
    for (int j = 0; j < (revWordVec[i].size() - 1); ++j) {
      if (ispunct(revWordVec[i][j+1].at(0))) {
        cout << revWordVec[i][j] << revWordVec[i][j + 1] << " ";
        j += 1;
      } 
      else {
        cout << revWordVec[i][j] << " ";
      }
    }
    cout << endl;
    cout << "ORIGINAL SENTIMENT: " << calculateSentiment(revStructVec[i]) << endl;
    cout << endl;
  }
}
int main() {
  // load sentiment into wordList and posList or negList
  vector<vector<string>> reviewLinesVectors(8);
  vector<vector<wordStruct>> reviewStructuresVectors(8);
  vector <wordStruct> wordList, posList, negList, reviewStructures;
  vector <string> reviewWords;
  int fileCheck = readFile(wordList, posList, negList);

    if (fileCheck == -1) {
        return 0;
    }
    else {
        //run through the reviews output to file
        readReviews(wordList, reviewStructures, reviewWords, reviewLinesVectors, reviewStructuresVectors);
    }
  PrintToFile(reviewLinesVectors, reviewStructuresVectors);
  return 0;
}





