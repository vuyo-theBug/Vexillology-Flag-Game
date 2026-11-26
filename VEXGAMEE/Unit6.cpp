#include "Unit6.h"
#include <cstdlib>
#include <ctime>
#include <map> // Include the map library
#include <vector> // Include the vector library
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.fmx"
TForm6 *Form6;

struct aQuestion {
    String country;
    String continent;
};

aQuestion myQuestions[31] = {
    {"Australia", "Oceania"},
    {"Brazil", "South America"},
    {"Canada", "North America"},
    {"United States", "North America"},
    {"Mexico", "North America"},
    {"Argentina", "South America"},
    {"Colombia", "South America"},
    {"Peru", "South America"},
    {"United Kingdom", "Europe"},
    {"Germany", "Europe"},
    {"France", "Europe"},
    {"Italy", "Europe"},
    {"Spain", "Europe"},
    {"Russia", "Europe"},
    {"China", "Asia"},
    {"India", "Asia"},
    {"Japan", "Asia"},
    {"South Korea", "Asia"},
    {"New Zealand", "Oceania"},
    {"South Africa", "Africa"},
    {"Nigeria", "Africa"},
    {"Egypt", "Africa"},
    {"Kenya", "Africa"},
    {"Saudi Arabia", "Asia"},
    {"Iran", "Asia"},
    {"Turkey", "Asia"},
    {"Pakistan", "Asia"},
    {"Indonesia", "Asia"},
    {"Thailand", "Asia"},
    {"Greece", "Europe"},
    {"Switzerland", "Europe"}
};

int myscore = 0;
int myquestionsAsked = 0;
int totalQuestions = 10;
bool isConfirmButton = true;
std::map<String, String> countryContinentMap; // Create a map to store country-continent pairs
std::vector<int> askedQuestionIndices; // Create a vector to store asked question indices
//---------------------------------------------------------------------------
__fastcall TForm6::TForm6(TComponent* Owner)
    : TForm(Owner)
{
    srand(time(0));
    AskNewQuestion();

    // Populate the country-continent map
    for (const auto& question : myQuestions) {
        countryContinentMap[question.country] = question.continent;
    }
}
//---------------------------------------------------------------------------
void __fastcall TForm6::ConfirmerClick(TObject *Sender)
{
    if (isConfirmButton) {
        String playerAnswer = Edit1->Text;
        String correctAnswer = countryContinentMap[myQuestions[askedQuestionIndices[myquestionsAsked]].country];

        bool isAnswerCorrect = (playerAnswer == correctAnswer);

        if (isAnswerCorrect) {
            myscore++;
            Label2->Text = "Correct!";
        } else {
            Label2->Text = "Wrong! The correct continent is: " + correctAnswer;
        }

        Confirmer->Text = "NEXT";
        isConfirmButton = false;

        // Update the score label
        Label3->Text = IntToStr(myscore);
    } else {
        // Move to the next question
        if (myquestionsAsked == totalQuestions - 1) {
            // Show the final score
            ShowMessage("Game over! Your score: " + IntToStr(myscore));

            myscore = 0;
            myquestionsAsked = 0;
            Label2->Text = "";
            Edit1->Text = "";
            Confirmer->Text = "CONFIRM";
            isConfirmButton = true;
            askedQuestionIndices.clear(); // Clear the asked question indices vector
        } else {
            // Ask a new random question
            myquestionsAsked++;
            AskNewQuestion();
            Confirmer->Text = "CONFIRM";
            isConfirmButton = true;
            Label2->Text = ""; // Clear Label2 when moving to the next question
        }
    }
}

void __fastcall TForm6::AskNewQuestion()
{
    int randomIndex;

    // Keep generating a random index until it's not in the askedQuestionIndices vector
    do {
        randomIndex = rand() % 30;
    } while (std::find(askedQuestionIndices.begin(), askedQuestionIndices.end(), randomIndex) != askedQuestionIndices.end());

    askedQuestionIndices.push_back(randomIndex); // Store the current question index in askedQuestionIndices

    String country = myQuestions[randomIndex].country;
    String continent = myQuestions[randomIndex].continent;

    TitleLabel->Text = "Which continent is " + country + " from?";
    Edit1->Text = "";
    Label2->Text = ""; // Clear the label initially
}
