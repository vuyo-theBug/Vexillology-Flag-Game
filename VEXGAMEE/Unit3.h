
//---------------------------------------------------------------------------

#ifndef Unit3H
#define Unit3H
//---------------------------------------------------------------------------

#include <System.Classes.hpp>
#include <FMX.Controls.hpp>
#include <FMX.Forms.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <FMX.StdCtrls.hpp>
#include <FMX.Types.hpp>
#include <FMX.Objects.hpp>
#include <vector>
#include <string>

class nQuestion {
public:
    std::string nText;
    std::string nAnswer1;
    std::string nAnswer2;
    std::string nAnswer3;
    std::string nAnswer4;
    int nCorrectAnswer;
    std::string nimage;

    nQuestion();
    nQuestion(std::string ntext, std::string nans1, std::string nans2, std::string nans3, std::string nans4, int ncorrectAns, std::string nimg);
};

class TForm3 : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label1;
    TLabel *Question;
    TLabel *Label3;
    TLabel *nPointsLabel;
    TLabel *Label4;
    TImage *flagImage;
    TLabel *nQuestionLabel;
    TRadioButton *AnswerRadioButton1;
    TRadioButton *AnswerRadioButton2;
    TRadioButton *AnswerRadioButton3;
    TRadioButton *AnswerRadioButton4;
    TButton *nConfirmButton;
    TPanel *Panel1;
    TLabel *nAnswerLabel;
    TLabel *nqNumber;
    TLabel *Label2;

    void __fastcall AnswerRadioButton1Change(TObject *Sender);
    void __fastcall AnswerRadioButton2Change(TObject *Sender);
    void __fastcall AnswerRadioButton3Change(TObject *Sender);
    void __fastcall AnswerRadioButton4Change(TObject *Sender);
    void __fastcall nConfirmButtonClick(TObject *Sender);

private:	// User declarations
    std::vector<nQuestion> nquestions;
    nQuestion ncurrentQuestion;
    int nselectedAnswer;
    int npoints;
    int nquestionNumber;
    const int maxQuestions;

public:		// User declarations
    __fastcall TForm3(TComponent* Owner);
};

extern PACKAGE TForm3 *Form3;
//---------------------------------------------------------------------------
#endif
