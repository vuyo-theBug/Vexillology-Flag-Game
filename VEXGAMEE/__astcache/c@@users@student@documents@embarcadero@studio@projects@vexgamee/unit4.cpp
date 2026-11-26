#include <fmx.h>
#pragma hdrstop
#include <vector>
#include <string>
#include <queue>
#include <random>
#include <algorithm>
#include <FMX.Objects.hpp>
#include <chrono>

#include "Unit4.h"

#pragma package(smart_init)
#pragma resource "*.fmx"

//hQuestion::hQuestion() {}

hQuestion::hQuestion(std::string htext, std::string hans1, std::string hans2, std::string hans3, std::string hans4, int hcorrectAns, std::string himg)
{
    hText = htext;
    hAnswer1 = hans1;
    hAnswer2 = hans2;
    hAnswer3 = hans3;
    hAnswer4 = hans4;
    hCorrectAnswer = hcorrectAns;
    himage = himg;
}

std::vector<hQuestion> hardQuestions()
{
    hQuestion questionArray[] = {
        hQuestion("Which country does this flag belong to?", "Antwerp", "Albania", "Belize", "Bermuda", 2, "Albania.jpg"),
        hQuestion("Which country does this flag belong to?", "Belize", "Antwerp", "Bhutan", "Dominica", 1, "Belize.jpg"),
        hQuestion("Which country does this flag belong to?", "Germany", "Austria", "Switzerland", "Netherlands", 4, "Netherlands.jpg"),
        hQuestion("Which country does this flag belong to?", "Russia", "Ukraine", "Kiribati", "Czech Republic", 3, "Kiribati.jpg"),
        hQuestion("Which country does this flag belong to?", "India", "Pakistan", "Mozambique", "Sri Lanka", 3, "Mozambique.jpg"),
        hQuestion("Which country does this flag belong to?", "Saudi Arabia", "Kyrgyzstan", "Qatar", "Kuwait", 2, "Kyrgyzstan.jpg"),
        hQuestion("Which country does this flag belong to?", "South Africa", "Nigeria", "Lebanon", "Kenya", 3, "Lebanon.jpg"),
        hQuestion("Which country does this flag belong to?", "Switzerland", "Germany", "Austria", "Sicily", 4, "Sicily.jpg"),
        hQuestion("Which country does this flag belong to?", "Pakistan", "India", "Somalia", "Afghanistan", 3, "Somalia.jpg"),
        hQuestion("Which country does this flag belong to?", "South Korea", "North Korea", "Japan", "China", 1, "SK.jpg"),
        hQuestion("Which country does this flag belong to?", "Somalia", "Guam", "Japan", "Saudi Arabia", 2, "Guam.jpg"),
        hQuestion("Which country does this flag belong to?", "West African", "Pakistan", "Haiti", "Cambodia", 3, "Haiti.jpg"),
        hQuestion("Which country does this flag belong to?", "Kazakhstan", "Bhutan", "Haiti", "Dominica", 1, "Kazakhstan.jpg"),
        hQuestion("Which country does this flag belong to?", "Bermuda", "U.S Virgin Islands", "Dominica", "North Caucasian Emirates", 4, "NCE.jpg"),
        hQuestion("Which country does this flag belong to?", "Sicily", "Kazakhstan", "United Arab Emirates", "Guam", 3, "UAE.jpg")
    };

    std::vector<hQuestion> questions(questionArray, questionArray + sizeof(questionArray) / sizeof(questionArray[0]));
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(questions.begin(), questions.end(), std::default_random_engine(seed));
    return questions;
}

TForm4* Form4;

__fastcall TForm4::TForm4(TComponent* Owner) : TForm(Owner),
    hmaxQuestions(10), hquestionNumber(1), hpoints(0), countdownTime(1000)
{
    hquestions = hardQuestions();
    hcurrentQuestion = hquestions.front();

    hQuestionLabel->Text = hcurrentQuestion.hText.c_str();
    hRadioButton1->Text = hcurrentQuestion.hAnswer1.c_str();
    hRadioButton2->Text = hcurrentQuestion.hAnswer2.c_str();
    hRadioButton3->Text = hcurrentQuestion.hAnswer3.c_str();
    hRadioButton4->Text = hcurrentQuestion.hAnswer4.c_str();
    flagsImage->Bitmap->LoadFromFile(ExtractFilePath(ParamStr(0)) + hcurrentQuestion.himage.c_str());
    hquestions.erase(hquestions.begin());
    hPointsLabel->Text = IntToStr(hpoints);
    hqNumber->Text = IntToStr(hquestionNumber);

    // Disable ConfirmButton initially
    hConfirmButton->Enabled = false;
}

void __fastcall TForm4::hRadioButton1Change(TObject* Sender)
{
    hConfirmButton->Enabled = true;
    hselectedAnswer = 1;
}

void __fastcall TForm4::hRadioButton2Change(TObject* Sender)
{
    hConfirmButton->Enabled = true;
    hselectedAnswer = 2;
}

void __fastcall TForm4::hRadioButton3Change(TObject* Sender)
{
    hConfirmButton->Enabled = true;
    hselectedAnswer = 3;
}

void __fastcall TForm4::hRadioButton4Change(TObject* Sender)
{
    hConfirmButton->Enabled = true;
    hselectedAnswer = 4;
}

void __fastcall TForm4::hConfirmButtonClick(TObject* Sender)
{
    if (hselectedAnswer == hcurrentQuestion.hCorrectAnswer)
        hpoints++;
    hpoints++;
    hPointsLabel->Text = IntToStr(hpoints);

    if (hquestionNumber < hmaxQuestions)
    {
        hquestionNumber++;
        hcurrentQuestion = hquestions.front();
        hQuestionLabel->Text = hcurrentQuestion.hText.c_str();
        hRadioButton1->Text = hcurrentQuestion.hAnswer1.c_str();
        hRadioButton2->Text = hcurrentQuestion.hAnswer2.c_str();
        hRadioButton3->Text = hcurrentQuestion.hAnswer3.c_str();
        hRadioButton4->Text = hcurrentQuestion.hAnswer4.c_str();
        flagsImage->Bitmap->LoadFromFile(ExtractFilePath(ParamStr(0)) + hcurrentQuestion.himage.c_str());
        hquestions.erase(hquestions.begin());
        hqNumber->Text = IntToStr(hquestionNumber);
        hRadioButton1->IsChecked = false;
        hRadioButton2->IsChecked = false;
        hRadioButton3->IsChecked = false;
        hRadioButton4->IsChecked = false;
        hConfirmButton->Enabled = false;
    }
    else
    {
        ShowMessage("Quiz Complete! Your score is: " + IntToStr(hpoints));
        Close();
    }
}

void __fastcall TForm4::Timer1Timer(TObject* Sender)
{
    TimerLabel->Text = IntToStr(countdownTime);
    countdownTime--;

    if (countdownTime < 0)
    {
        Timer1->Enabled = false;
        ShowMessage("Time's up! Your score is: " + IntToStr(hpoints));
        Close();
    }
}

