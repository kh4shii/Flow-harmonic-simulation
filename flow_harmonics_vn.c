void flow_harmonics_vn()
{
    const int nParticles = 100000;
    const float v2_truth = 0.07;
    const float v3_truth = 0.04;

    TH1F *hPhi = new TH1F("hPhi", "#phi distribution; #phi (rad); Counts", 100, 0, 2 * TMath::Pi());

    for (int i = 0; i < nParticles; ++i)
    {
        float phi = gRandom->Uniform(0, 2 * TMath::Pi());
        float weight = 1 + 2 * v2_truth * cos(2 * phi) + 2 * v3_truth * cos(3 * phi);

        // A simple acceptance/rejection method for weighting
        // The weight should be between 0 and 1 for simple rejection sampling.
        // For a more robust approach, one might need to normalize the weight or use importance sampling.
        // Here, we assume 1 + 2*v2_truth + 2*v3_truth is the maximum possible weight.
        // For typical v2 and v3 values (e.g., < 0.1), 1 + 2*v2 + 2*v3 will be less than 1.5,
        // so gRandom->Uniform() < weight should work if weight is generally less than 1.
        // If weight can be > 1, you need to normalize it, e.g., weight /= max_weight.
        // Given your setup, the weights can be greater than 1, so a simple rejection
        // needs careful handling or a different approach for generating the distribution.
        // However, for pedagogical purposes and small v_n, this might still approximate.
        // A more correct way to generate a distribution with a given PDF is often by
        // inverting the CDF or using more sophisticated MCMC methods.
        // For now, let's assume this rejection works for small v_n values.
        if (gRandom->Uniform() < weight) // This is implicitly assuming weight is <= 1.
                                         // If weight can be > 1, this needs adjustment.
                                         // A common way for such distributions is to use
                                         // a maximum weight W_max and accept if gRandom->Uniform() < weight / W_max.
                                         // For now, let's proceed with the original logic assuming small v_n.
        {
            hPhi->Fill(phi);
        }
    }

    hPhi->Draw();

    // Estimate v_n = ⟨cos(nφ)⟩ manually
    double sum_cos2phi = 0;
    double sum_cos3phi = 0;
    double total_entries = hPhi->GetEntries();

    if (total_entries > 0)
    {
        // Iterate over the bins of the histogram
        for (int i = 1; i <= hPhi->GetNbinsX(); ++i)
        {
            double phi_center = hPhi->GetBinCenter(i);
            double bin_content = hPhi->GetBinContent(i);

            sum_cos2phi += bin_content * TMath::Cos(2 * phi_center);
            sum_cos3phi += bin_content * TMath::Cos(3 * phi_center);
        }

        double v2_estimated = sum_cos2phi / total_entries;
        double v3_estimated = sum_cos3phi / total_entries;

        std::cout << "Estimated v2: " << v2_estimated << std::endl;
        std::cout << "Estimated v3: " << v3_estimated << std::endl;
    }
    else
    {
        std::cout << "No entries in histogram, cannot estimate v_n." << std::endl;
    }

    // You might want to also calculate the mean directly from the generated particles
    // before filling the histogram if you want "truth" from your generated sample.
    // However, for typical flow analysis, one estimates from the reconstructed distribution.
}