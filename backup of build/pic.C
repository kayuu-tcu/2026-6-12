void pic() {
    // 打开 ROOT 文件
  
    TFile* f = TFile::Open("Edeposit.root");
TTree* tree = (TTree*)f->Get("tree");

int EventID;
tree->SetBranchAddress("EventID", &EventID);

    Double_t EnterX[6], EnterY[6];

    // 绑定分支（按你真实变量改）
    for (int i = 0; i < 6; i++) {
        tree->SetBranchAddress(Form("EnterX%d", i), &EnterX[i]);
        tree->SetBranchAddress(Form("EnterY%d", i), &EnterY[i]);
    }

    TGraph2D *g = new TGraph2D();

    int point = 0;

    Long64_t nentries = tree->GetEntries();

    for (Long64_t j = 0; j < nentries; j++) {
        tree->GetEntry(j);

        // if (EventID != 1) continue;

        for (int i = 0; i < 6; i++) {
            // X = 层编号
            // Y = EnterX
            // Z = EnterY
            g->SetPoint(point, i, EnterX[i], EnterY[i]);
            point++;
        }
    }

    TCanvas *c1 = new TCanvas("c1","3D",800,600);
    g->Draw("P0");

    g->GetXaxis()->SetTitle("Layer (0-5)");
    g->GetYaxis()->SetTitle("EnterX");
    g->GetZaxis()->SetTitle("EnterY");
}