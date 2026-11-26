//---------------------------------------------------------------------------
#include <fmx.h>
#include <ctime>
#pragma hdrstop
#include <vector>
#include <string>
#include <queue>
#include <random>
#include <algorithm>
#include <FMX.Objects.hpp>
#include <chrono>

#include "Unit3.h"
#include "Unit4.h"
//---------------------------------------------------------------------------
#pragma hdrstop
#pragma package(smart_init)
#pragma resource "*.fmx"

nQuestion::nQuestion()
{
}

nQuestion::nQuestion(std::string ntext, std::string nans1, std::string nans2, std::string nans3, std::string nans4, int ncorrectAns, std::string nimg)
{
    nText = ntext;
    nAnswer1 = nans1;
    nAnswer2 = nans2;
    nAnswer3 = nans3;
    nAnswer4 = nans4;
    nCorrectAnswer = ncorrectAns;
    nimage = nimg;
}

std::vector<nQuestion> normalQuestions()
{
    nQuestion questionArray[] = {
        nQuestion("Which country does this flag belong to?", "Nigeria", "Ghana", "South Africa", "Kenya", 2, "Ghana.jpg"),
        nQuestion("Which country does this flag belong to?", "Turkey", "Greece", "Egypt", "Kuwait", 1, "Turkey.jpg"),
        nQuestion("Which country does this flag belong to?", "Germany", "Austria", "Switzerland", "Netherlands", 4, "Netherlands.jpg"),
        nQuestion("Which country does this flag belong to?", "India", "Pakistan", "Bangladesh", "Sri Lanka", 3, "India.jpg"),
        nQuestion("Which country does this flag belong to?", "Russia", "Ukraine", "Poland", "Czech Republic", 3, "Poland.jpg"),
        nQuestion("Which country does this flag belong to?", "Saudi Arabia", "United Arab Emirates", "Qatar", "Kuwait", 2, "UAE.jpg"),
        nQuestion("Which country does this flag belong to?", "South Africa", "Nigeria", "Egypt", "Kenya", 3, "Egypt.jpg"),
        nQuestion("Which country does this flag belong to?", "Switzerland", "Germany", "Austria", "France", 4, "France.jpg"),
        nQuestion("Which country does this flag belong to?", "Pakistan", "India", "Bangladesh", "Afghanistan", 3, "Bangladesh.jpg"),
        nQuestion("Which country does this flag belong to?", "South Korea", "North Korea", "Japan", "China", 1, "SK.jpg"),
        nQuestion("Which country does this flag belong to?", "Canada", "United States", "Mexico", "Brazil", 2, "USA.jpg"),
        nQuestion("Which country does this flag belong to?", "Spain", "Italy", "Portugal", "Greece", 3, "Portugal.jpg"),
        nQuestion("Which country does this flag belong to?", "Argentina", "Brazil", "Chile", "Peru", 1, "Argentina.jpg"),
        nQuestion("Which country does this flag belong to?", "Australia", "New Zealand", "Fiji", "Papua New Guinea", 1, "Australia.jpg"),
        nQuestion("Which country does this flag belong to?", "Sweden", "Norway", "Finland", "Denmark", 2, "Norway.jpg"),
        nQuestion("Which country does this flag belong to?", "Thailand", "Vietnam", "Cambodia", "Myanmar", 3, "Cambodia.jpg"),
        nQuestion("Which country does this flag belong to?", "Egypt", "Morocco", "Algeria", "Tunisia", 4, "Tunisia.jpg"),
        nQuestion("Which country does this flag belong to?", "Colombia", "Venezuela", "Ecuador", "Peru", 1, "Colombia.jpg"),
        nQuestion("Which country does this flag belong to?", "Japan", "China", "South Korea", "Taiwan", 2, "China.jpg"),
        nQuestion("Which country does this flag belong to?", "Germany", "France", "Spain", "Italy", 1, "Germany.jpg"),
    };

    std::vector<nQuestion> theQuestions(questionArray, questionArray + 20);

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(theQuestions.begin(), theQuestions.end(), std::default_random_engine(seed));

    theQuestions.resize(10);  // Resize the vector to contain only 10 questions

    return theQuestions;
}

TForm3* Form3;

//---------------------------------------------------------------------------
__fastcall TForm3::TForm3(TComponent* Owner)
    : TForm(Owner), maxQuestions(10), nquestionNumber(1), npoints(0) // Initialize nquestionNumber and npoints to 1 and 0 respectively
{
    nquestions = normalQuestions();
    ncurrentQuestion = nquestions.front();

    nQuestionLabel->Text = ncurrentQuestion.nText.c_str();
    AnswerRadioButton1->Text = ncurrentQuestion.nAnswer1.c_str();
    AnswerRadioButton2->Text = ncurrentQuestion.nAnswer2.c_str();
    AnswerRadioButton3->Text = ncurrentQuestion.nAnswer3.c_str();
    AnswerRadioButton4->Text = ncurrentQuestion.nAnswer4.c_str();
    flagImage->Bitmap->LoadFromFile(ExtractFilePath(ParamStr(0)) + ncurrentQuestion.nimage.c_str());
    nquestions.erase(nquestions.begin());
    nPointsLabel->Text = IntToStr(npoints);
    nqNumber->Text = IntToStr(nquestionNumber);

    // Disable ConfirmButton initially
    nConfirmButton->Enabled = false;
}

//---------------------------------------------------------------------------
void __fastcall TForm3::AnswerRadioButton1Change(TObject* Sender)
{
    nselectedAnswer = 1;

    // Enable ConfirmButton if a choice is selected
    nConfirmButton->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TForm3::AnswerRadioButton2Change(TObject* Sender)
{
    nselectedAnswer = 2;

    // Enable ConfirmButton if a choice is selected
    nConfirmButton->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TForm3::AnswerRadioButton3Change(TObject* Sender)
{
    nselectedAnswer = 3;

    // Enable ConfirmButton if a choice is selected
    nConfirmButton->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TForm3::AnswerRadioButton4Change(TObject* Sender)
{
    nselectedAnswer = 4;

    // Enable ConfirmButton if a choice is selected
    nConfirmButton->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TForm3::nConfirmButtonClick(TObject* Sender)
{
    if (nConfirmButton->Text == "CONFIRM")
    {
        if ((AnswerRadioButton1->IsChecked && nselectedAnswer == ncurrentQuestion.nCorrectAnswer) ||
            (AnswerRadioButton2->IsChecked && nselectedAnswer == ncurrentQuestion.nCorrectAnswer) ||
            (AnswerRadioButton3->IsChecked && nselectedAnswer == ncurrentQuestion.nCorrectAnswer) ||
            (AnswerRadioButton4->IsChecked && nselectedAnswer == ncurrentQuestion.nCorrectAnswer))
        {
            npoints += 10;
            nquestionNumber++;
            nPointsLabel->Text = IntToStr(npoints);
            nqNumber->Text = IntToStr(nquestionNumber);
            nAnswerLabel->Text = "CORRECT";
        }
        else if (nselectedAnswer == 0)  // Check if no answer is selected
        {
            // Display the correct answer
            switch (ncurrentQuestion.nCorrectAnswer)
            {
                case 1:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer1.c_str();
                    break;
                case 2:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer2.c_str();
                    break;
                case 3:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer3.c_str();
                    break;
                case 4:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer4.c_str();
                    break;
            }
        }
        else
        {
            npoints -= 5;  // Subtract 5 points for incorrect answer
            if (npoints < 0) {
                npoints = 0; // Reset points to 0 if they go below 0
            }
            nPointsLabel->Text = IntToStr(npoints);
            nquestionNumber++;
            nqNumber->Text = IntToStr(nquestionNumber);

            // Display the correct answer
            switch (ncurrentQuestion.nCorrectAnswer)
            {
                case 1:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer1.c_str();
                    break;
                case 2:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer2.c_str();
                    break;
                case 3:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer3.c_str();
                    break;
                case 4:
                    nAnswerLabel->Text = ncurrentQuestion.nAnswer4.c_str();
                    break;
            }
        }
        nConfirmButton->Text = "NEXT";
    }
    else if (nConfirmButton->Text == "NEXT")
    {
        if (nquestionNumber <= maxQuestions)
        {
            if (nquestions.size() > 0 && npoints < maxQuestions * 10)
            {
                ncurrentQuestion = nquestions.front();

                nQuestionLabel->Text = ncurrentQuestion.nText.c_str();
                AnswerRadioButton1->Text = ncurrentQuestion.nAnswer1.c_str();
                AnswerRadioButton2->Text = ncurrentQuestion.nAnswer2.c_str();
                AnswerRadioButton3->Text = ncurrentQuestion.nAnswer3.c_str();
                AnswerRadioButton4->Text = ncurrentQuestion.nAnswer4.c_str();
                flagImage->Bitmap->LoadFromFile(ExtractFilePath(ParamStr(0)) + ncurrentQuestion.nimage.c_str());

                nquestions.erase(nquestions.begin());
                AnswerRadioButton1->IsChecked = false;
                AnswerRadioButton2->IsChecked = false;
                AnswerRadioButton3->IsChecked = false;
                AnswerRadioButton4->IsChecked = false;
                nAnswerLabel->Text = "";
                nConfirmButton->Text = "CONFIRM";
                nqNumber->Text = IntToStr(nquestionNumber);

                // Disable ConfirmButton for the next question until a choice is selected
                nConfirmButton->Enabled = false;
            }
            else
            {
                nConfirmButton->Text = "NEXT";
				Form4->Show();
            }
        }
        else
        {
		   // nConfirmButton->Enabled = false;
           Form4->Show();
        }
    }
}
