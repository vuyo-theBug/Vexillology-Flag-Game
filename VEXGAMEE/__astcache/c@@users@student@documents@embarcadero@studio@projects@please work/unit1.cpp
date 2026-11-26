//---------------------------------------------------------------------------

#include <fmx.h>
#pragma hdrstop

#include "Unit1.h"
#include "Unit2.h"
#include "Unit5.h"
#include "Unit6.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.fmx"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::PlayButtonClick(TObject *Sender)
{
                Form2->Show();
}
//---------------------------------------------------------------------------



void __fastcall TForm1::SettingsButtonClick(TObject *Sender)
{
			   Form5->Show();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::GuesserButtonClick(TObject *Sender)
{
			     Form6->Show();
}
//---------------------------------------------------------------------------

