void einit()
{

TFile* f = TFile::Open("Edeposit.root");
TTree* tree = (TTree*)f->Get("electron");
//tree->Print();
tree->Draw("eInit>>h(1000, 0.0001, 0.01)");
}