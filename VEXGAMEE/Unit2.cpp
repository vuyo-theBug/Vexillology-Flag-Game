//---------------------------------------------------------------------------
#include <fmx.h>
#pragma hdrstop

#include <ctime>
#include <vector>
#include <string>
#include <queue>
#include <random>
#include <algorithm>
#include <chrono>

#include "Unit2.h"
#include "Unit3.h"

#pragma package(smart_init)
#pragma resource "*.fmx"

Question::Question() {}

Question::Question(std::string text, std::string ans1, std::string ans2, int correctAns, std::string img) {
    Text = text;
    Answer1 = ans1;
    Answer2 = ans2;
    CorrectAnswer = correctAns;
    Image = img;
}

std::vector<Question> easyQuestions() {
    Question questionArray[] = {
        Question("Does this flag belong to Spain?", "True", "False", 1, "Spain.jpg"),
        Question("Does this flag belong to Argentina?", "True", "False", 2, "Uruguay.jpg"),
        Question("Does this flag belong to Brazil?", "True", "False", 1, "Brazil.jpg"),
        Question("Does this flag belong to Portugal?", "True", "False", 2, "Bangladesh.jpg"),
        Question("Does this flag belong to South Africa?", "True", "False", 1, "SouthAfrica.jpg"),
        Question("Does this flag belong to USA?", "True", "False", 2, "Australia.jpg"),
        Question("Does this flag belong to Canada?", "True", "False", 1, "Canada.jpg"),
        Question("Does this flag belong to France?", "True", "False", 2, "Netherlands.jpg"),
        Question("Does this flag belong to Italy?", "True", "False", 1, "Italy.jpg"),
        Question("Does this flag belong to England?", "True", "False", 2, "Sweden.jpg"),
        Question("Does this flag belong to Nigeria?", "True", "False", 1, "Nigeria.jpg"),
        Question("Does this flag belong to Chile?", "True", "False", 2, "Poland.jpg"),
        Question("Does this flag belong to Angola?", "True", "False", 1, "Angola.jpg"),
        Question("Does this flag belong to Ghana?", "True", "False", 1, "Ghana.jpg"),
        Question("Does this flag belong to Norway?", "True", "False", 2, "Sweden.jpg"),
        Question("Does this flag belong to Colombia?", "True", "False", 1, "Colombia.jpg"),
        Question("Does this flag belong to Germany?", "True", "False", 1, "Germany.jpg"),
        Question("Does this flag belong to Greece?", "True", "False", 1, "Greece.jpg"),
        Question("Does this flag belong to Finland?", "True", "False", 1, "Finland.jpg"),
        Question("Does this flag belong to Singapore?", "True", "False", 1, "Singapore.jpg")
    };

    std::vector<Question> theQuestions(questionArray, questionArray + 20);

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(theQuestions.begin(), theQuestions.end(), std::default_random_engine(seed));

    return std::vector<Question>(theQuestions.begin(), theQuestions.begin() + 10);
}

std::vector<Question> questions;
Question easyCurrentQuestion;
int easySelectedAnswer;
int easyPoints = 0;
int questionNumber = 0;  // Initialize questionNumber to 0

TForm2 *Form2;

__fastcall TForm2::TForm2(TComponent* Owner) : TForm(Owner) {
    questions = easyQuestions();
    easyCurrentQuestion = questions.front();
    QuestionLabel->Text = easyCurrentQuestion.Text.c_str();
    RadioButton1->Text = easyCurrentQuestion.Answer1.c_str();
    RadioButton2->Text = easyCurrentQuestion.Answer2.c_str();

    // Load the image
    Image1->Bitmap->LoadFromFile(easyCurrentQuestion.Image.c_str());

    questions.erase(questions.begin());
    PointsLabel->Text = IntToStr(easyPoints);
    qNumber->Text = IntToStr(++questionNumber);  // Increment questionNumber and assign to qNumber->Text

    ConfirmButton->Enabled = false; // Disable the confirmButton initially
    AnswerLabel->Text = "Please select an answer.";
}

void __fastcall TForm2::RadioButton1Change(TObject *Sender) {
    easySelectedAnswer = 1;
    UpdateConfirmButtonState();
}

void __fastcall TForm2::RadioButton2Change(TObject *Sender) {
    easySelectedAnswer = 2;
    UpdateConfirmButtonState();
}

void __fastcall TForm2::ConfirmButtonClick(TObject *Sender) {
    if (ConfirmButton->Text == "CONFIRM") {
        if (easySelectedAnswer == easyCurrentQuestion.CorrectAnswer) {
            easyPoints += 5;
            PointsLabel->Text = IntToStr(easyPoints);
            AnswerLabel->Text = "CORRECT";
        } else {
            AnswerLabel->Text = "INCORRECT :(";
        }

        // Display the correct answer
        if (easyCurrentQuestion.CorrectAnswer == 1) {
            AnswerLabel->Text = "The correct answer is: " + String(easyCurrentQuestion.Answer1.c_str());
        } else if (easyCurrentQuestion.CorrectAnswer == 2) {
            AnswerLabel->Text = "The correct answer is: " + String(easyCurrentQuestion.Answer2.c_str());
        }

        ConfirmButton->Text = "NEXT";
        ConfirmButton->Enabled = true; // Enable the confirmButton after confirming the answer
        ClearSelectedAnswer(); // Clear the selected answer
    } else if (ConfirmButton->Text == "NEXT") {
        if (questions.size() > 0 && easyPoints < 50) {  // Limit to 10 questions
            easyCurrentQuestion = questions.front();

            QuestionLabel->Text = easyCurrentQuestion.Text.c_str();
            RadioButton1->Text = easyCurrentQuestion.Answer1.c_str();
            RadioButton2->Text = easyCurrentQuestion.Answer2.c_str();

            // Load the image
            Image1->Bitmap->LoadFromFile(easyCurrentQuestion.Image.c_str());

            questions.erase(questions.begin());
            easySelectedAnswer = 0;  // Reset the selected answer to 0
            AnswerLabel->Text = "Please select an answer.";
            ConfirmButton->Text = "CONFIRM";
            qNumber->Text = IntToStr(++questionNumber);  // Increment questionNumber and assign to qNumber->Text

            ConfirmButton->Enabled = false; // Disable the confirmButton initially for the next question
            ClearSelectedAnswer(); // Clear the selected answer
        } else {
            ConfirmButton->Text = "NEXT";
            ConfirmButton->Enabled = false; // Disable the confirmButton when the game ends
            Form3->Show();
        }
    }
}

void __fastcall TForm2::UpdateConfirmButtonState() {
    if (easySelectedAnswer == 0 && ConfirmButton->Text == "CONFIRM") {
        ConfirmButton->Enabled = false;  // Disable the confirmButton when no answer is selected
    } else {
        ConfirmButton->Enabled = true;  // Enable the confirmButton when an answer is selected or it says "NEXT"
    }
}

void __fastcall TForm2::ClearSelectedAnswer() {
    RadioButton1->IsChecked = false;
    RadioButton2->IsChecked = false;
    easySelectedAnswer = 0;
    UpdateConfirmButtonState();
}
