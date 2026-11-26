//---------------------------------------------------------------------------
#ifndef Unit2H
#define Unit2H

#include <fmx.h>
#include <FMX.Controls.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <FMX.Objects.hpp>
#include <FMX.StdCtrls.hpp>
#include <FMX.Types.hpp>
#include <System.Classes.hpp>
#include <string>
#include <vector>

class Question {
public:
  std::string Text;
  std::string Answer1;
  std::string Answer2;
  int CorrectAnswer;
  std::string Image;

  Question();
  Question(std::string text, std::string ans1, std::string ans2, int correctAns, std::string img);
};

std::vector<Question> easyQuestions();

class TForm2 : public TForm
{
__published:	// IDE-managed Components
	TLabel *QuestionLabel;
	TRadioButton *RadioButton1;
	TRadioButton *RadioButton2;
	TButton *ConfirmButton;
	TLabel *AnswerLabel;
	TLabel *Label1;
	TLabel *PointsLabel;
	TLabel *Label2;
	TLabel *qNumber;
	TImage *Image1;
	TLabel *Label5;  // Add this line

	void __fastcall RadioButton1Change(TObject *Sender);
	void __fastcall RadioButton2Change(TObject *Sender);
	void __fastcall ConfirmButtonClick(TObject *Sender);
	void __fastcall UpdateConfirmButtonState();
	  void __fastcall				  ClearSelectedAnswer();


private:	// User declarations
	std::vector<Question> questions;
	Question easyCurrentQuestion;
	int easySelectedAnswer;
	int easyPoints;
	int questionNumber;

public:		// User declarations
	__fastcall TForm2(TComponent* Owner);
};

extern PACKAGE TForm2 *Form2;

#endif
