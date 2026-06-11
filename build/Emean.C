void Emean()
{
    TFile* file = TFile::Open("Edeposit.root");
    TTree* tree = (TTree*)file->Get("tree");

    // 定义总能量沉积
    tree->SetAlias("Edep_sum",
        "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");

    std::vector<double> z_vec;
    std::vector<double> mean_vec;
    std::vector<double> err_vec;

    for (int z = 25; z <= 60; z++)
    {
        // ---------- cut ----------
        TCut cut = Form("Z == %d", z);

        // ---------- histogram ----------
        TString hname = Form("h_%d", z);
        TH1D *h = new TH1D(hname, "", 1000, 0, 1400);

        // 填充
        tree->Draw(Form("Edep_sum>>%s", hname.Data()), cut, "goff");

        // 找峰值
        double peak = h->GetBinCenter(h->GetMaximumBin());

        // ---------- Gaussian fit ----------
        TString fname = Form("gaus_%d", z);

        TF1 *gaus = new TF1(fname, "gaus",
                            peak - 50,
                            peak + 50);

        gaus->SetParameters(h->GetMaximum(), peak, 5.0);

        h->Fit(gaus, "QRL");

        TF1 *fitFunc = h->GetFunction(fname);

        if (!fitFunc)
        {
            std::cout << "Z = " << z
                      << "  Fit failed!" << std::endl;

            delete h;
            continue;
        }

        // ---------- parameters ----------
        double mean     = fitFunc->GetParameter(1);
        double mean_err = fitFunc->GetParError(1);

        // 保存
        z_vec.push_back(z);
        mean_vec.push_back(mean);
        err_vec.push_back(mean_err);

        // 输出
        std::cout << "Z = " << z
                  << "  Edep_sum Mean = "
                  << mean << " ± " << mean_err
                  << std::endl;

        delete h;
    }

    // ========== draw ==========
    TCanvas *c1 = new TCanvas("c1",
                              "Edep_sum Mean vs Z",
                              800, 600);

    TGraphErrors *gr = new TGraphErrors(
        z_vec.size(),
        &z_vec[0],
        &mean_vec[0],
        nullptr,
        &err_vec[0]);

    gr->SetTitle("Mean Edep_sum vs Z;Z;Mean Edep_sum");
    gr->SetMarkerStyle(20);
    gr->SetMarkerColor(kRed);
    gr->SetLineColor(kRed);
    gr->SetLineWidth(2);

    gr->Draw("AP");
}