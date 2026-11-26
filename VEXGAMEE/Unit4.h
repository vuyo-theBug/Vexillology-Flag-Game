//---------------------------------------------------------------------------

#ifndef Unit4H
#define Unit4H

#include <FMX.Controls.hpp>
#include <FMX.Forms.hpp>
#include <FMX.Layouts.hpp>
#include <FMX.ListBox.hpp>
#include <FMX.StdCtrls.hpp>
#include <FMX.Types.hpp>
#include <FMX.Objects.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <System.Classes.hpp>

#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>

class hQuestion
{
public:
    std::string hText;
    std::string hAnswer1;
    std::string hAnswer2;
    std::string hAnswer3;
    std::string hAnswer4;
    int hCorrectAnswer;
    std::string himage;

    hQuestion() {}
    hQuestion(std::string htext, std::string hans1, std::string hans2, std::string hans3, std::string hans4, int hcorrectAns, std::string himg);
};

std::vector<hQuestion> hardQuestions();

class TForm4 : public TForm
{
__published:	// IDE-managed Components
    TImage *flagsImage;
    TLabel *hQuestionLabel;
    TRadioButton *hRadioButton1;
    TRadioButton *hRadioButton2;
    TRadioButton *hRadioButton3;
    TRadioButton *hRadioButton4;
    TButton *hConfirmButton;
    TLabel *hAnswerLabel;
    TLabel *hPointsLabel;
    TLabel *hqNumber;
    TLabel *TimerLabel;
    TTimer *Timer1;

    void __fastcall hRadioButton1Change(TObject *Sender);
    void __fastcall hRadioButton2Change(TObject *Sender);
    void __fastcall hRadioButton3Change(TObject *Sender);
    void __fastcall hRadioButton4Change(TObject *Sender);
    void __fastcall hConfirmButtonClick(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);

private:	// User declarations
    std::vector<hQuestion> hquestions;
    hQuestion hcurrentQuestion;
    int hmaxQuestions;
    int hquestionNumber;
    int hpoints;
    int hselectedAnswer;
    int countdownTime;

public:		// User declarations
    __fastcall TForm4(TComponent* Owner);
};

extern TForm4 *Form4;

#endif
