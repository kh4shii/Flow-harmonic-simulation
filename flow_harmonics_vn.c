// Generate azimuthal angles with known v2 and v3, then measure them back.
// Run: root -l -b -q flow_harmonics_vn.c
#include <TCanvas.h>
#include <TF1.h>
#include <TH1F.h>
#include <TMath.h>
#include <TRandom3.h>
#include <iostream>

void flow_harmonics_vn()
{
    const int nParticles = 100000;
    const double v2_truth = 0.07;
    const double v3_truth = 0.04;
    const double wMax = 1 + 2 * v2_truth + 2 * v3_truth; // largest possible weight

    TRandom3 rng(42);
    TH1F *hPhi = new TH1F("hPhi", "Azimuthal distribution;#phi (rad);particles", 100, 0, 2 * TMath::Pi());

    double sum2 = 0, sum3 = 0;
    int n = 0;
    while (n < nParticles)
    {
        double phi = rng.Uniform(0, 2 * TMath::Pi());
        double weight = 1 + 2 * v2_truth * cos(2 * phi) + 2 * v3_truth * cos(3 * phi);
        // keep the angle with probability weight / wMax
        if (rng.Uniform(0, wMax) > weight)
            continue;
        hPhi->Fill(phi);
        sum2 += cos(2 * phi);
        sum3 += cos(3 * phi);
        ++n;
    }

    // The event plane is fixed at zero, so v_n = <cos(n phi)>
    double error = 1 / sqrt(2.0 * n);
    std::cout << "v2: true " << v2_truth << ", measured " << sum2 / n << " +- " << error << "\n";
    std::cout << "v3: true " << v3_truth << ", measured " << sum3 / n << " +- " << error << "\n";

    TCanvas *c = new TCanvas("c", "flow", 800, 600);
    hPhi->SetStats(0);
    hPhi->SetMinimum(0);
    hPhi->Draw("E");
    TF1 *f = new TF1("f", "[0]*(1+2*[1]*cos(2*x)+2*[2]*cos(3*x))", 0, 2 * TMath::Pi());
    f->SetParameters(n / 100.0, v2_truth, v3_truth);
    f->Draw("SAME");
    c->SaveAs("flow_phi.png");
}
