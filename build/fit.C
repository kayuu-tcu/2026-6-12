void fit()
{
    TFile* file = TFile::Open("Edeposit.root");
    TTree* tree = (TTree*)file->Get("tree");
tree->SetAlias("Edep_sum","Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");
tree->SetAlias("IonEdep_sum","IonEdep0 + IonEdep1 + IonEdep2 + IonEdep3 + IonEdep4 + IonEdep5");
tree->SetAlias("e_Edep_sum","ElecEdep0 + ElecEdep1 + ElecEdep2 + ElecEdep3 + ElecEdep4 + ElecEdep5");
tree->SetAlias("Eloss", "EnterEnergy - ExitEnergy");
std::vector<double> z_vec;
    std::vector<double> res_vec;
    std::vector<double> err_vec;
    std::vector<double> zsigma_vec;    
    std::vector<double> zsigma_err_vec;  
    
    for (int z = 23; z <= 60; z++)
    {
        // 1. 构造 cut
        TCut cut = Form("Z == %d", z);
          TString var = "Edep_sum";
        //////find peak in a temp histogram
       TString tmpname = Form("h_tmp_%d", z);
       TH1D *h_tmp = new TH1D(tmpname, "", 1000, 0, 1000);
        tree->Draw(Form("%s>>%s", var.Data(), tmpname.Data()), cut, "goff");
        double peak = h_tmp->GetBinCenter(h_tmp->GetMaximumBin());
            delete h_tmp;
          // 2. 每次循环用不同 histogram 名字（非常重要！）
        TString hname = Form("h_%d", z);
        TH1D *h = new TH1D(hname, "", 1000, peak - 30, peak + 30);

        // 3. 填充（不画图）
      
        tree->Draw(Form("%s>>%s", var.Data(), hname.Data()), cut, "goff");

       TF1 *gaus = new TF1("gaus", "gaus", peak - 10, peak + 10);
        gaus->SetParameters(h->GetMaximum(), peak, 5.0); 

        // 5. 高斯拟合（建议加范围！）
        h->Fit(gaus, "QRL");
        // 如果不稳 → 改成：
        // h->Fit("gaus", "Q", "", 180, 240);

        TF1 *fitFunc = h->GetFunction("gaus");

        if (!fitFunc) {
            std::cout << "Z = " << z << "  Fit failed!" << std::endl;
             delete h;
            continue;
        }

        // 6. 取参数
        double mean  = fitFunc->GetParameter(1);
        double sigma = fitFunc->GetParameter(2);

        double mean_err  = fitFunc->GetParError(1);
        double sigma_err = fitFunc->GetParError(2);
        double resolution = (sigma / mean) * 100.0;
        double resolution_err = resolution * sqrt(pow(sigma_err/sigma, 2) + pow(mean_err/mean, 2));
        double zsigma = 0.5 * (z * sigma) / mean;
        double zsigma_err = zsigma * sqrt(pow(sigma_err/sigma, 2) + pow(mean_err/mean, 2));

        // 存储数据
        z_vec.push_back(z);
        res_vec.push_back(resolution);
        err_vec.push_back(resolution_err);
        zsigma_vec.push_back(zsigma);           // 新增
        zsigma_err_vec.push_back(zsigma_err);   // 新增


        // 7. 输出
        std::cout << "Z = " << z 
                  << "  Mean = " << mean << " ± " << mean_err
                  << "  Sigma = " << sigma << " ± " << sigma_err
                  << "  NDF = " << fitFunc->GetNDF()
                  << "  Resolution = " << resolution << " ± " << resolution_err << " %"
                  << std::endl;
                

        delete h;
    }
    // ========== drawing energy loss resolution ==========
    TCanvas *c1 = new TCanvas("c1", "Resolution vs Z", 800, 600);
    TGraphErrors *gr = new TGraphErrors(z_vec.size(), &z_vec[0], &res_vec[0], nullptr, &err_vec[0]);
    gr->SetTitle("Energy Resolution;Z;Resolution (%)");
    gr->SetMarkerStyle(20);
    gr->SetMarkerColor(kBlue);
    gr->SetLineColor(kBlue);
    gr->SetLineWidth(2);
    gr->Draw("AP");

    // ========== drawing z*sigma ==========
    // TCanvas *c2 = new TCanvas("c2", "Zsigma vs Z", 800, 600);
    // TGraphErrors *gr2 = new TGraphErrors(z_vec.size(), &z_vec[0], &zsigma_vec[0], nullptr, &zsigma_err_vec[0]);
    // gr2->SetTitle("Zsigma vs Atomic Number;Z;Zsigma");
    // gr2->SetMarkerStyle(20);
    // gr2->SetMarkerColor(kRed);
    // gr2->SetLineColor(kRed);
    // gr2->SetLineWidth(2);
    // gr2->Draw("AP");
    // c2->SaveAs("zsigma_vs_Z.png");


}