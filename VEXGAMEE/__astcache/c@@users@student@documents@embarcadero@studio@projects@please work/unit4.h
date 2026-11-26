//---------------------------------------------------------------------------

#ifndef Unit4H
#define Unit4H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <FMX.Controls.hpp>
#include <FMX.Forms.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <FMX.StdCtrls.hpp>
#include <FMX.Types.hpp>
#include <FMX.Objects.hpp>
//---------------------------------------------------------------------------
class TForm4 : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TLabel *Label2;
	TLabel *Label3;
	TLabel *hPointsLabel;
	TLabel *Label4;
	TImage *Image1;
	TLabel *hQuestionLabel;
	TRadioButton *hRadioButton1;
	TRadioButton *hRadioButton2;
	TRadioButton *hRadioButton3;
	TRadioButton *hRadioButton4;
	TButton *hConfirmButton;
	TPanel *Panel1;
	TLabel *hAnswerLabel;
	void __fastcall hRadioButton1Change(TObject *Sender);
	void __fastcall hRadioButton2Change(TObject *Sender);
	void __fastcall hRadioButton3Change(TObject *Sender);
	void __fastcall hRadioButton4Change(TObject *Sender);
	void __fastcall hConfirmButtonClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm4(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm4 *Form4;
//---------------------------------------------------------------------------
#endif
