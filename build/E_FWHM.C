void E_FWHM()
{
    TFile* file = TFile::Open("Edeposit.root");
    TTree* tree = (TTree*)file->Get("tree");
    
    // 因为 EnterEnergy 单位已经是 MeV，所以直接除以 A 得到 MeV/u
    tree->SetAlias("EnergyPerA", "EnterEnergy / A");
    tree->SetAlias("Edep_sum", "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");
    
    std::vector<double> energy_vec;
    std::vector<double> res_vec;
    std::vector<double> err_vec;
    
    // 定义目标能量值 (MeV/u)，对应你设置的 5 个能量点
    std::vector<double> targetEnergies = {200.0, 400.0, 600.0, 800.0, 1000.0};
    
    std::cout << "=== Processing discrete energies ===" << std::endl;
    std::cout << "Total entries: " << tree->GetEntries() << std::endl;
    
    // 对每个目标能量进行处理
    for (double targetE : targetEnergies)
    {
        double tolerance = 10.0;  // MeV/u，允许 ±10 MeV 的误差
        TCut cut = Form("abs(EnergyPerA - %f) < %f", targetE, tolerance);
        
        // 创建直方图存储 Edep_sum (单位 MeV)
        TString hname = Form("h_energy_%.0f", targetE);
        TH1D *h = new TH1D(hname, "", 800, 0, 2000);
        
        // 绘制并填充直方图
        tree->Draw(Form("Edep_sum>>%s", hname.Data()), cut, "goff");
        
        Double_t entries = h->GetEntries();
        std::cout << Form("\nEnergy = %.0f MeV/u, entries = %.0f", targetE, entries) << std::endl;
        
        if (entries < 50) {
            std::cout << "  Insufficient statistics, skipping!" << std::endl;
            delete h;
            continue;
        }
        
        // 找到峰值位置
        double peak = h->GetBinCenter(h->GetMaximumBin());
        
        // 高斯拟合
        double fitRange = 80.0;
        TF1 *gaus = new TF1("gaus", "gaus", peak - fitRange, peak + fitRange);
        gaus->SetParameters(h->GetMaximum(), peak, 30.0);
        
        // 执行拟合
        h->Fit(gaus, "QRL");
        
        TF1 *fitFunc = h->GetFunction("gaus");
        
        if (!fitFunc) {
            std::cout << "  Fit failed!" << std::endl;
            delete h;
            delete gaus;
            continue;
        }
        
        // 提取参数
        double mean   = fitFunc->GetParameter(1);
        double sigma  = fitFunc->GetParameter(2);
        double mean_err   = fitFunc->GetParError(1);
        double sigma_err  = fitFunc->GetParError(2);
        
        // 计算 FWHM/Energy [%]
        const double FWHM_FACTOR = 2.35482;
        double resolution = (FWHM_FACTOR * sigma / mean) * 100.0;
        double resolution_err = resolution * sqrt(pow(sigma_err/sigma, 2) + pow(mean_err/mean, 2));
        
        // 存储
        energy_vec.push_back(targetE);
        res_vec.push_back(resolution);
        err_vec.push_back(resolution_err);
        
        // 输出
        std::cout << Form("  Mean Edep = %.1f ± %.1f MeV", mean, mean_err) << std::endl;
        std::cout << Form("  FWHM/Energy = %.2f ± %.2f %%", resolution, resolution_err) << std::endl;
        
        delete h;
        delete gaus;
    }
    
    if (energy_vec.empty()) {
        std::cout << "\nNo valid energy points!" << std::endl;
        return;
    }
    
    // ========== 画图部分 ==========
    TCanvas *c1 = new TCanvas("c1", "Energy Resolution vs Incident Energy", 800, 600);
    
    TGraphErrors *gr = new TGraphErrors(energy_vec.size(), &energy_vec[0], &res_vec[0], nullptr, &err_vec[0]);
    
    gr->SetTitle("Energy Resolution for Kr-84;Incident Energy (MeV/u);FWHM/Energy Deposit [%]");
    gr->SetMarkerStyle(20);
    gr->SetMarkerSize(1.5);
    gr->SetMarkerColor(kBlue);
    gr->SetLineColor(kBlue);
    gr->SetLineWidth(2);
    
    // 设置纵轴范围为 0-10%
    gr->GetHistogram()->SetTitle("Energy Resolution for Kr-84;Incident Energy (MeV/u);FWHM/Energy Deposit [%]");
    gr->GetHistogram()->SetMinimum(0.0);
    gr->GetHistogram()->SetMaximum(10.0);
    
    gr->Draw("AP");
    
    // 添加理论拟合曲线：Resolution = a/sqrt(E) + b
    if (energy_vec.size() >= 3) {
        TF1 *fit = new TF1("fit", "[0]/sqrt(x) + [1]", 
                          energy_vec.front(), energy_vec.back());
        
        fit->SetParameters(res_vec[0] * sqrt(energy_vec[0]), 0.0);
        gr->Fit(fit, "Q");
        
        fit->SetLineColor(kRed);
        fit->SetLineStyle(2);
        fit->SetLineWidth(2);
        fit->Draw("same");
        
        double a = fit->GetParameter(0);
        double b = fit->GetParameter(1);
        double a_err = fit->GetParError(0);
        double b_err = fit->GetParError(1);
        
        std::cout << "\n=== Fit Result ===" << std::endl;
        std::cout << Form("Resolution = (%.2f ± %.2f)/sqrt(E) + (%.2f ± %.2f) %%", 
                          a, a_err, b, b_err) << std::endl;
        
        double chi2 = fit->GetChisquare();
        int ndf = fit->GetNDF();
        std::cout << Form("Chi2/NDF = %.2f / %d = %.2f", chi2, ndf, chi2/ndf) << std::endl;
    }
    
    // 添加图例
    TLegend *leg = new TLegend(0.65, 0.75, 0.89, 0.88);
    leg->AddEntry(gr, "Geant4 Simulation", "EP");
    if (energy_vec.size() >= 3) leg->AddEntry((TObject*)0, "Fit: a/#sqrt{E}+b", "L");
    leg->SetBorderSize(0);
    leg->Draw();
    
    c1->Update();

    
    // 打印表格
    std::cout << "\n=== Summary Table ===" << std::endl;
    std::cout << "Energy (MeV/u) | FWHM/Energy (%) | Error (%)" << std::endl;
    std::cout << "----------------|------------------|-----------" << std::endl;
    for (size_t i = 0; i < energy_vec.size(); i++) {
        std::cout << Form("%10.0f       | %9.2f        | %6.2f", 
                          energy_vec[i], res_vec[i], err_vec[i]) << std::endl;
    }
    
  
}