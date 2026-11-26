//---------------------------------------------------------------------------

#include <fmx.h>
#pragma hdrstop
#include <ctime>
#include <vector>
#include <string>
#include <queue>
#include <random>
#include <algorithm>

#include "Unit2.h"
#include "Unit3.h"

#pragma package(smart_init)
#pragma resource "*.fmx"

class Question {
public:
  std::string Text;
  std::string Answer1;
  std::string Answer2;
  int CorrectAnswer;
  std::string image;

  Question() {}
  Question(std::string text, std::string ans1, std::string ans2, int correctAns, std::string img) {
	Text = text;
	Answer1 = ans1;
    Answer2 = ans2;
    CorrectAnswer = correctAns;
    image = img;
  }
};

std::vector<Question> easyQuestions() {
  Question questionArray[] = {
    Question("Does this flag belong to Spain?", "True", "False", 1, "Spain.png"),
	Question("Does this flag belong to Argentina?", "True", "False", 2, "Uruguay.jpg"),
    Question("Does this flag belong to Brazil?", "True", "False", 1, "Brazil.jpg"),
    Question("Does this flag belong to Portugal?", "True", "False", 2, "Bangladesh.png"),
	Question("Does this flag belong to South Africa?", "True", "False", 1, "SouthAfrica.jpg"),
	Question("Does this flag belong to USA?", "True", "False", 2, "Australia.jpg"),
	Question("Does this flag belong to Canada?", "True", "False", 1, "Canada.jpg"),
	Question("Does this flag belong to France?", "True", "False", 2, "Netherlands.jpg"),
	Question("Does this flag belong to Italy?", "True", "False", 1, "Italy.jpg"),
	Question("Does this flag belong to England?", "True", "False", 2, "Sweden.jpg"),
	Question("Does this flag belong to Nigeria?", "True", "False", 1, "Italy.jpg"),
	Question("Does this flag belong to Chile?", "True", "False", 2, "Italy.jpg"),
	Question("Does this flag belong to Angola?", "True", "False", 1, "Italy.jpg"),
	Question("Does this flag belong to Ghana?", "True", "False", 1, "Italy.jpg"),
	Question("Does this flag belong to Norway?", "True", "False", 2, "Italy.jpg"),
	Question("Does this flag belong to Colombia?", "True", "False", 2, "Italy.jpg"),
	Question("Does this flag belong to Germany?", "True", "False", 1, "Italy.jpg"),
	Question("Does this flag belong to Greece?", "True", "False", 2, "Italy.jpg"),
	Question("Does this flag belong to Finland?", "True", "False", 1, "Italy.jpg"),
	Question("Does this flag belong to Singapore?", "True", "False", 1, "Italy.jpg"),
  };

  std::vector<Question> thequestions(questionArray, questionArray + 20);

  std::random_device rd;
  std::mt19937 gen(rd());
  std::shuffle(thequestions.begin(), thequestions.end(), gen);

  return std::vector<Question>(thequestions.begin(), thequestions.begin() + 10);

}

std::vector<Question> questions;
Question easycurrentQuestion;
int easyselectedAnswer;
int easypoints = 0;
int questionNumber=1;

TForm2 *Form2;

__fastcall TForm2::TForm2(TComponent* Owner) : TForm(Owner) {
    questions = easyQuestions();
  easycurrentQuestion = questions.front();
  QuestionLabel->Text = easycurrentQuestion.Text.c_str();
  RadioButton1->Text = easycurrentQuestion.Answer1.c_str();
  RadioButton2->Text = easycurrentQuestion.Answer2.c_str();

  questions.erase(questions.begin());
  PointsLabel->Text = IntToStr(easypoints);
  qNumber->Text=IntToStr(questionNumber);
}

void __fastcall TForm2::RadioButton1Change(TObject *Sender) {
  easyselectedAnswer = 1;
}

void __fastcall TForm2::RadioButton2Change(TObject *Sender) {
  easyselectedAnswer = 2;
}

void __fastcall TForm2::ConfirmButtonClick(TObject *Sender) {
  if (ConfirmButton->Text == "CONFIRM") {
	if (RadioButton1->IsChecked && easyselectedAnswer == easycurrentQuestion.CorrectAnswer ||
		RadioButton2->IsChecked && easyselectedAnswer == easycurrentQuestion.CorrectAnswer) {
	  easypoints += 5;
	  questionNumber++;
	  PointsLabel->Text = IntToStr(easypoints);
	  qNumber->Text=IntToStr(questionNumber);
	  AnswerLabel->Text = "CORRECT";
	} else {
	  AnswerLabel->Text = "INCORRECT :( ";// + IntToStr(easycurrentQuestion.CorrectAnswer);
	}
	ConfirmButton->Text = "NEXT";
  } else if (ConfirmButton->Text == "NEXT") {
	if (questions.size() > 0 && easypoints < 50) {  // Limit to 10 questions
	  easycurrentQuestion = questions.front();

	  QuestionLabel->Text = easycurrentQuestion.Text.c_str();
	  RadioButton1->Text = easycurrentQuestion.Answer1.c_str();
	  RadioButton2->Text = easycurrentQuestion.Answer2.c_str();

	  questions.erase(questions.begin());
	  RadioButton1->IsChecked = false;
	  RadioButton2->IsChecked = false;

	  AnswerLabel->Text = "";
	  ConfirmButton->Text = "CONFIRM";
	  questionNumber++;
	  qNumber->Text = IntToStr(questionNumber);
	} else {
	  ConfirmButton->Text = "NEXT";
	  Form3->Show();
	}
  }
}

