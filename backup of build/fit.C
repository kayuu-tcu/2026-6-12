void fit()
{
    //========================
    // 选择使用哪种量
    //========================
    TString var = "Edep_sum";
    // TString var = "Edep_sum";

    //========================
    // 打开文件
    //========================
    TFile* file1 = TFile::Open("Edeposit_Xe_Ati_0.5atm.root");
    TFile* file2 = TFile::Open("Edeposit_Xe_Ati_1.5atm.root");

    TTree* tree1 = (TTree*)file1->Get("tree");
    TTree* tree2 = (TTree*)file2->Get("tree");

    //========================
    // alias
    //========================
    tree1->SetAlias("Edep_sum",
        "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");

    tree1->SetAlias("IonEdep_sum",
        "IonEdep0 + IonEdep1 + IonEdep2 + IonEdep3 + IonEdep4 + IonEdep5");
    tree1->SetAlias("e_Edep_sum","ElecEdep0 + ElecEdep1 + ElecEdep2 + ElecEdep3 + ElecEdep4 + ElecEdep5");
    tree2->SetAlias("Edep_sum",
        "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");

    tree2->SetAlias("IonEdep_sum",
        "IonEdep0 + IonEdep1 + IonEdep2 + IonEdep3 + IonEdep4 + IonEdep5");
    tree2->SetAlias("e_Edep_sum","ElecEdep0 + ElecEdep1 + ElecEdep2 + ElecEdep3 + ElecEdep4 + ElecEdep5");

    //========================
    // 存储数据
    //========================
    std::vector<double> z_vec;

    std::vector<double> res1_vec;
    std::vector<double> err1_vec;

    std::vector<double> res2_vec;
    std::vector<double> err2_vec;

    //========================
    // loop over Z
    //========================
    for (int z = 70; z <= 92; z++)
    {
        z_vec.push_back(z);

        TCut cut = Form("Z == %d", z);

        //==================================================
        // P10
        //==================================================
        TString hname1 = Form("h1_%d", z);

        TH1D *h1 = new TH1D(hname1, "", 1000, 0, 5000);

        tree1->Draw(Form("%s>>%s", var.Data(), hname1.Data()),
                    cut,
                    "goff");

        double peak1 = h1->GetBinCenter(h1->GetMaximumBin());

        TF1 *gaus1 = new TF1(Form("gaus1_%d", z),
                             "gaus",
                             peak1 - 50,
                             peak1 + 50);

        gaus1->SetParameters(h1->GetMaximum(), peak1, 5.0);

        h1->Fit(gaus1, "QRL");

        TF1 *fitFunc1 = h1->GetFunction(Form("gaus1_%d", z));

        double mean1  = fitFunc1->GetParameter(1);
        double sigma1 = fitFunc1->GetParameter(2);

        double mean1_err  = fitFunc1->GetParError(1);
        double sigma1_err = fitFunc1->GetParError(2);

        double resolution1 =
            (sigma1 / mean1) * 100.0;

        double resolution1_err =
            resolution1 *
            sqrt(pow(sigma1_err / sigma1, 2)
            + pow(mean1_err / mean1, 2));

        res1_vec.push_back(resolution1);
        err1_vec.push_back(resolution1_err);

        //==================================================
        // Xe
        //==================================================
        TString hname2 = Form("h2_%d", z);

        TH1D *h2 = new TH1D(hname2, "", 1000, 0, 6000);

        tree2->Draw(Form("%s>>%s", var.Data(), hname2.Data()),
                    cut,
                    "goff");

        double peak2 = h2->GetBinCenter(h2->GetMaximumBin());

        TF1 *gaus2 = new TF1(Form("gaus2_%d", z),
                             "gaus",
                             peak2 - 50,
                             peak2 + 50);

        gaus2->SetParameters(h2->GetMaximum(), peak2, 5.0);

        h2->Fit(gaus2, "QRL");

        TF1 *fitFunc2 = h2->GetFunction(Form("gaus2_%d", z));

        double mean2  = fitFunc2->GetParameter(1);
        double sigma2 = fitFunc2->GetParameter(2);

        double mean2_err  = fitFunc2->GetParError(1);
        double sigma2_err = fitFunc2->GetParError(2);

        double resolution2 =
            (sigma2 / mean2) * 100.0;

        double resolution2_err =
            resolution2 *
            sqrt(pow(sigma2_err / sigma2, 2)
            + pow(mean2_err / mean2, 2));

        res2_vec.push_back(resolution2);
        err2_vec.push_back(resolution2_err);

        std::cout << "Z = " << z
                  << "   P10 Resolution = "
                  << resolution1 << " ± "
                  << resolution1_err << " %"
                  << "   Xe Resolution = "
                  << resolution2 << " ± "
                  << resolution2_err << " %"
                  << std::endl;

        delete h1;
        delete h2;
    }

    //========================
    // 作图
    //========================
    TCanvas *c1 = new TCanvas(
        "c1",
        "Resolution Comparison",
        800,
        600);

    TGraphErrors *gr1 = new TGraphErrors(
        z_vec.size(),
        &z_vec[0],
        &res1_vec[0],
        nullptr,
        &err1_vec[0]);

    TGraphErrors *gr2 = new TGraphErrors(
        z_vec.size(),
        &z_vec[0],
        &res2_vec[0],
        nullptr,
        &err2_vec[0]);

    gr1->SetTitle(
        Form("%s Resolution Comparison;Z;Resolution (%%)",
        var.Data()));

    gr1->SetMarkerStyle(20);
    gr1->SetMarkerColor(kBlue);
    gr1->SetLineColor(kBlue);

    gr2->SetMarkerStyle(21);
    gr2->SetMarkerColor(kRed);
    gr2->SetLineColor(kRed);

    gr1->Draw("AP");
    gr1->GetYaxis()->SetRangeUser(0.2,0.5);
    gr2->Draw("P SAME");

    auto leg = new TLegend(0.65,0.75,0.88,0.88);

    leg->AddEntry(gr1,"0.5atm","lp");
    leg->AddEntry(gr2,"1.5atm","lp");

    leg->Draw();
}