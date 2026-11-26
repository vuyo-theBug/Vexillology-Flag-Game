//---------------------------------------------------------------------------

#include <fmx.h>
#pragma hdrstop

#include "Unit5.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.fmx"
TForm5 *Form5;
//---------------------------------------------------------------------------
__fastcall TForm5::TForm5(TComponent* Owner)
	: TForm(Owner)
{
	   MediaPlayer1 = new TMediaPlayer (this);
	   MediaPlayer1->FileName = "C:\\Users\\Student\\Documents\\Embarcadero\\Studio\\Projects\\VEXGAMEE\\Win32\\Debug\\GameMusico\\gamemusic.wav ";
}
//---------------------------------------------------------------------------
void __fastcall TForm5::Switch2Switch(TObject *Sender)
{
			if (Switch2->IsChecked)
		MediaPlayer1->Play();
					 else
		MediaPlayer1->Stop();
}
//---------------------------------------------------------------------------


