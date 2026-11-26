//---------------------------------------------------------------------------
#include <fmx.h>
#pragma hdrstop
#include <ctime>
#include <vector>
#include <string>
#include <queue>
#include <random>
#include <algorithm>

#include "Unit4.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.fmx"
class hQuestion {
public:
	char* hText;
	char* hAnswer1;
	char* hAnswer2;
	char* hAnswer3;
	char* hAnswer4;
	int hCorrectAnswer;
	String himage;

	hQuestion() {}
	hQuestion(char* htext, char* hans1, char* hans2, char* hans3, char* hans4, int hcorrectAns, String himg) {
		hText = htext;
		hAnswer1 = hans1;
		hAnswer2 = hans2;
		hAnswer3 = hans3;
		hAnswer4 = hans4;
		hCorrectAnswer = hcorrectAns;
		himage = himg;
	}
};
std::queue<hQuestion> hardQuestions() {
	std::vector<hQuestion> hquestionVector = {
		hQuestion("Which country does this flag belong to?", "Antwerp", "Albenia", "Belize", "Bermuda", 2, "Albenia.jpg"),
		hQuestion("Which country does this flag belong to?", "Balezi", "Antwerp", "Bhutan", "Dominica", 1, "Balezi.jpg"),
		hQuestion("Which country does this flag belong to?", "Germany", "Austria", "Switzerland", "Netherlands", 4, "Netherlands.jpg"),
		hQuestion("Which country does this flag belong to?", "Russia", "Ukraine", "Kiribati", "Czech Republic", 3, "Kiribati.jpg"),
		hQuestion("Which country does this flag belong to?", "India", "Pakistan", "Mozambique", "Sri Lanka", 3, "Mozambique.jpg"),
		hQuestion("Which country does this flag belong to?", "Saudi Arabia", "Kyrgyzstan", "Qatar", "Kuwait", 2, "Kyrgyzstan.jpg"),
		hQuestion("Which country does this flag belong to?", "South Africa", "Nigeria", "Lebanon","Kenya", 3, "Lebanon.jpg"),
		hQuestion("Which country does this flag belong to?", "Switzerland", "Germany", "Austria", "Sicily", 4, "Sicily.jpg"),
		hQuestion("Which country does this flag belong to?", "Pakistan", "India", "Somalia", "Afghanistan", 3, "Somalia.jpg"),
		hQuestion("Which country does this flag belong to?", "South Korea", "North Korea", "Japan", "China", 1, "SK.jpg"),
		hQuestion("Which country does this flag belong to?", "Somalia", " Guam", "Japan","Saudi Arabia", 2, "Guam.jpg"),
		hQuestion("QWhich country does this flag belong to?", "West African", "Pakistan", "Haiti", "Answer 4", 3, "Haiti.jpg"),
		hQuestion("Which country does this flag belong to?", "Kazakstan", "Bhutan", "Haiti", "Dominica", 1, "Kazakstan.jpg"),
		hQuestion("Which country does this flag belong to?", "Bermuda", "U.S Virgin Islands", "Dominica", "North Caucasian Emirates", 4, "NCE.jpg"),
		hQuestion("Which country does this flag belong to?", "Sicily", "Kazakstan", "United Arab Emirates", "Guam", 3, "UAE.jpg"),
		hQuestion("Which country does this flag belong to?", "Somalia", "Lebanon", "Zambia", "Japan", 2, "Lebanon.jpg"),
		hQuestion("Which country does this flag belong to?", "China", "England", "Cambodia", "West African", 4, "WA.jpg"),
		hQuestion("Which country does this flag belong to?", "U.S Virgin Islands", "Belize", "Bermuda", "Antwerp", 1, "UVI.jpg"),
		hQuestion("Which country does this flag belong to?", "West African", "India", "Northern Marianas Islands", "Haiti", 3, "NMI.jpg"),
		hQuestion("Which country does this flag belong to?", "North Korea", "Philippines", "Switzerland", "Qatar", 2, "Philippines.jpg")
	};

	// Shuffle the question vector
	std::random_device rd;
	std::mt19937 g(rd());
	std::shuffle(hquestionVector.begin(), hquestionVector.end(), g);

	std::queue<hQuestion> hquestions;
	for (int i = 0; i < 10; i++) {
		hquestions.push(hquestionVector[i]);
	}

	return hquestions;
}

std::queue<hQuestion> hquestions;
hQuestion hcurrentQuestion;
int hselectedAnswer;
int hpoints = 0;
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
	hquestions = hardQuestions();
	hcurrentQuestion = hquestions.front();

	hQuestionLabel->Text = hcurrentQuestion.hText;
	hRadioButton1->Text = hcurrentQuestion.hAnswer1;
	hRadioButton2->Text = hcurrentQuestion.hAnswer2;
	hRadioButton3->Text = hcurrentQuestion.hAnswer3;
	hRadioButton4->Text = hcurrentQuestion.hAnswer4;

	hquestions.pop();
	hPointsLabel->Text = IntToStr(hpoints);
}
//---------------------------------------------------------------------------
void __fastcall TForm4::hRadioButton1Change(TObject *Sender)
{
	hselectedAnswer = 1;
}
//---------------------------------------------------------------------------

void __fastcall TForm4::hRadioButton2Change(TObject *Sender)
{
	hselectedAnswer = 2;
}
//---------------------------------------------------------------------------

void __fastcall TForm4::hRadioButton3Change(TObject *Sender)
{
	hselectedAnswer = 3;
}
//---------------------------------------------------------------------------

void __fastcall TForm4::hRadioButton4Change(TObject *Sender)
{
	hselectedAnswer = 4;
}
//---------------------------------------------------------------------------

void __fastcall TForm4::hConfirmButtonClick(TObject *Sender)
{
	if (hselectedAnswer == hcurrentQuestion.hCorrectAnswer) {
		hpoints += 15;
		hPointsLabel->Text = IntToStr(hpoints);
	}

	if (!hquestions.empty()) {
		hcurrentQuestion = hquestions.front();
		hQuestionLabel->Text = hcurrentQuestion.hText;
		hRadioButton1->Text = hcurrentQuestion.hAnswer1;
		hRadioButton2->Text = hcurrentQuestion.hAnswer2;
		hRadioButton3->Text = hcurrentQuestion.hAnswer3;
		hRadioButton4->Text = hcurrentQuestion.hAnswer4;

		hquestions.pop();
		hRadioButton1->IsChecked = false;
		hRadioButton2->IsChecked = false;
		hRadioButton3->IsChecked = false;
		hRadioButton4->IsChecked = false;
    }
	else {
	    hConfirmButton->isEnabled=false;
		hConfirmButton->Text = "END";
	}
}
