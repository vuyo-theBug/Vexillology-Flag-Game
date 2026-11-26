//---------------------------------------------------------------------------

#ifndef Unit2H
#define Unit2H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <FMX.Controls.hpp>
#include <FMX.Forms.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <FMX.Objects.hpp>
#include <FMX.StdCtrls.hpp>
#include <FMX.Types.hpp>
//---------------------------------------------------------------------------
class TForm2 : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TLabel *Label2;
	TImage *Image1;
	TLabel *QuestionLabel;
	TRadioButton *RadioButton1;
	TRadioButton *RadioButton2;
	TButton *ConfirmButton;
	TPanel *Panel1;
	TLabel *AnswerLabel;
	TLabel *Label3;
	TLabel *PointsLabel;
	TLabel *Label4;
	TLabel *qNumber;
	void __fastcall RadioButton1Change(TObject *Sender);
	void __fastcall RadioButton2Change(TObject *Sender);
	void __fastcall ConfirmButtonClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm2(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm2 *Form2;
//---------------------------------------------------------------------------
#endif
