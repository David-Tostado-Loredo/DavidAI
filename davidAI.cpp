/**  
 * Break up question into characters. 
 * These characters will go into a vector in R^128.
 * 
 * Ask user for input
 * Break up question into characters (same as the vector for the question).
 * 
 * For v1.0, 
    * simply compare dot product between input vector and every question vector.
    * Return answer that corresponds to largest dot product.
 * 
*/

#include <vector>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <functional>
#include <iterator>
#include <limits>
#include <tuple>


using namespace std;

/* Vector output contains the number of occurences of ASCII characters. output.at(i) returns the ascii character at (i+1) */
void stringToVector(const string &input, vector<int> &output){
    for(int i = 0; i < static_cast<int>(input.size()); i++){
        output.at(input.at(i))++;
    }
}
void vectorOfStringsToASCIIVector(const vector<string> inputs, vector<vector<int> > &output){
    vector<int> vectorSizeHolder(128);
    vector<vector<int> > tempVectorHolder(inputs.size(), vectorSizeHolder);
    for(size_t i = 0; i < inputs.size(); i++){
        stringToVector(inputs.at(i), tempVectorHolder.at(i));
    }
    output = tempVectorHolder;
}

template <typename T>
void printVector(vector<T> &vectorToPrint){
    for(size_t i = 0; i < vectorToPrint.size(); i++){
        cout << i  << ": " << vectorToPrint.at(i) << endl;
    }
    cout << endl;
}

double calculateDistance(const vector<int> &vector1, const vector<int> &vector2){
    vector<int> differenceVector;
    transform(vector1.begin(), vector1.end(), vector2.begin(), back_inserter(differenceVector), minus<int>());

    double sum = 0;
    for(int value : differenceVector){
        sum += (value*value);
    }
    return sqrt((sum));
}
/** Finds shortest distance between vector1 and all vectors in vector of vectors vectorsToCompare 
 * @returns a tuple. First element: the distance. Second Element: the vector index
*/
pair<double, int> shortestDistance(const vector<int> &vector1, const vector<vector<int> > &vectorsToCompare){
    double shortestSoFar = numeric_limits<double>::infinity();
    double shortestIndex = -1;
    for(size_t i = 0; i < vectorsToCompare.size(); i++){
        double distance = calculateDistance(vector1, vectorsToCompare.at(i));
        if(distance < shortestSoFar){
            shortestSoFar = distance;
            shortestIndex = i;
        }
    }

    return {shortestSoFar, shortestIndex};
}

void readInQuestionAndAnswerData(vector<string> &questions, vector<string> &answers, istream &input){
    string tempSentence;
    vector<string> temp;
    // bool inQuote = false;
    // bool inQuestion = true;
    input >> tempSentence;
    while(getline(input, tempSentence, ',')){
        // if(!inQuote && word.back()== ','){
        //     inQuestion = false;
        // }
        //     if(word.end)
        temp.push_back(tempSentence);
    }

    for(size_t i = 0; i < temp.size(); i++){
        string sentence = temp.at(i);
        int position = sentence.find("\n");
        if(position != -1){
            string question = sentence.substr(position+1,sentence.size()-position-1);
            questions.push_back(question);
        }
        string answer = sentence.substr(0,position - 1);

        answers.push_back(answer);
    }
    answers.erase(answers.begin());
}

int main(){

    ifstream data("Data.csv");
    
    if(!data.is_open()){
        cout << "Data no open :(";
        return 1;
    }

    string input;
    
    cin >> input;

    vector<vector<int> > questionsVector;
    vector<vector<int> > answersVector;
    vector<int> inputVector(128);

    vector<string> questions;
    vector<string> answers;

    readInQuestionAndAnswerData(questions, answers, data);
    data.close();

    vectorOfStringsToASCIIVector(questions, questionsVector);
    vectorOfStringsToASCIIVector(answers, answersVector);
    stringToVector(input, inputVector);

    cout << shortestDistance(inputVector, questionsVector).first << endl;

    cout << (answers.at(shortestDistance(inputVector, questionsVector).second)) << endl;

    // printVector(questionsVector.at(0));

    for(size_t i = 0; i < questionsVector.size(); i++){
        cout << i << ": " << calculateDistance(inputVector, questionsVector.at(i)) << "-->" << answers.at(i) <<endl;
    }

    return 0;
}