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
//---------------------------------------------------------------------------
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
	void __fastcall AnswerRadioButton1Change(TObject *Sender);
	void __fastcall AnswerRadioButton2Change(TObject *Sender);
	void __fastcall AnswerRadioButton3Change(TObject *Sender);
	void __fastcall AnswerRadioButton4Change(TObject *Sender);
	void __fastcall nConfirmButtonClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm3(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm3 *Form3;
//---------------------------------------------------------------------------
#endif
