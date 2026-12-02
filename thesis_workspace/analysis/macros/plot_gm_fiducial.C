// Run from the repository root with ROOT in the hep environment:
// root -l -b -q thesis_workspace/analysis/macros/plot_gm_fiducial.C
// root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","sm_vs_gm")'
//
// This macro assumes positive, equal nominal event weights within each sample.
// See results/gm/samples.json for the GM weight and sample provenance.
// Sumw2 gives approximate per-bin MC counting errors. The normalized shape
// treats its denominator as fixed. Bin covariances, generator integration
// uncertainty and systematic uncertainties are outside this calculation.

#include <TBranch.h>
#include <TCanvas.h>
#include <TColor.h>
#include <TFile.h>
#include <TH1D.h>
#include <TGraphErrors.h>
#include <TLatex.h>
#include <TLegend.h>
#include <TLine.h>
#include <TMarker.h>
#include <TTree.h>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <map>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
namespace fs = std::filesystem;

struct Observable {
    const char* branch;
    const char* label;
    const char* unit;
    int bins;
    double low;
    double high;
    int comparisonBins;
    double comparisonHigh;
    double zoomHigh = 0.0;
    int scanBins = 0;
};

// The comparison extends the GM upper edges while preserving the bin widths.
// Upper edges are exclusive. All ranges must contain every selected entry.
const Observable observables[] = {
    {"lepton1_pt", "Leading lepton p_{T}",    "GeV", 60,   0,  600,  95,  950, 0, 110},
    {"lepton2_pt", "Subleading lepton p_{T}", "GeV", 24,   0,  240,  35,  350, 0, 40},
    {"mll",        "m_{ll}",                  "GeV", 28,   0,  280, 165, 1650, 350},
    {"met",        "E_{T}^{miss}",            "GeV", 32,   0,  640,  42,  840},
    {"mjj",        "m_{jj}",                  "GeV", 30, 500, 6500,  30, 6500, 0, 31},
    {"dy_jj",      "|#Delta y_{jj}|",         "",    28,   2,    9,  28,    9},
    {"jet1_pt",    "Leading jet p_{T}",       "GeV", 38,  50, 1000,  50, 1300, 0, 74},
    {"jet2_pt",    "Subleading jet p_{T}",    "GeV", 24,  25,  445,  45,  812.5},
};

struct Sample {
    const char* id;
    const char* label;
    const char* rootPath;
    const char* ratesPath;
    int color;
    const char* ratesKey = nullptr;
    int mass = 0;
    int marker = 0;
};

struct Rates {
    Long64_t generated;
    Long64_t selected;
    double generatorFb;
    double fiducialFb;
    double generatorErrorFb = 0;
    double efficiency = 0;
    double efficiencyError = 0;
    double fiducialMcFb = 0;
    double fiducialIntegrationFb = 0;
};

struct Histograms {
    std::unique_ptr<TH1D> raw;
    std::unique_ptr<TH1D> normalized;
    std::unique_ptr<TH1D> differential;
};

void require(bool condition, const std::string& message)
{
    if (!condition)
        throw std::runtime_error(message);
}

// The existing numeric exports use plain, unquoted CSV fields.
std::vector<std::string> splitCsv(const std::string& line)
{
    std::vector<std::string> fields;
    std::istringstream input(line);
    for (std::string field; std::getline(input, field, ',');) {
        if (!field.empty() && field.back() == '\r')
            field.pop_back();
        fields.push_back(field);
    }
    return fields;
}

Rates loadRates(const fs::path& path, const std::string& sampleId,
                bool readUncertainties)
{
    std::ifstream input(path);
    std::string line;
    require(static_cast<bool>(std::getline(input, line)),
            "Cannot read rates from " + path.string());

    std::map<std::string, std::size_t> columns;
    const auto header = splitCsv(line);
    for (std::size_t i = 0; i < header.size(); ++i)
        columns.emplace(header[i], i);

    for (; std::getline(input, line);) {
        if (line.empty() || line == "\r")
            continue;
        const auto fields = splitCsv(line);
        const auto field = [&](const char* name) -> const std::string& {
            return fields.at(columns.at(name));
        };
        if (field("sample") == sampleId) {
            // In these exports "generated" is the analyzed sample size,
            // including the 10k EW+ subset of the 50k parent.
            Rates rates{std::stoll(field("generated")), std::stoll(field("selected")),
                        std::stod(field("generator_fb")), std::stod(field("fiducial_fb"))};
            require(rates.selected > 0 && rates.generated >= rates.selected &&
                    std::isfinite(rates.generatorFb) && rates.generatorFb > 0 &&
                    std::isfinite(rates.fiducialFb) && rates.fiducialFb > 0,
                    "Invalid normalization metadata for " + sampleId);
            if (readUncertainties) {
                rates.generatorErrorFb = std::stod(field("generator_integration_error_fb"));
                rates.efficiency = std::stod(field("acceptance"));
                rates.efficiencyError = std::stod(field("acceptance_mc_stat"));
                rates.fiducialMcFb = std::stod(field("fiducial_mc_stat_fb"));
                rates.fiducialIntegrationFb = std::stod(field("fiducial_propagated_integration_error_fb"));
                const auto agrees = [](double actual, double expected) {
                    return std::abs(actual - expected) <= 1e-8 * std::abs(expected);
                };
                require(std::isfinite(rates.generatorErrorFb) && rates.generatorErrorFb > 0 &&
                        agrees(rates.efficiency, double(rates.selected) / rates.generated) &&
                        agrees(rates.efficiencyError, std::sqrt(rates.efficiency *
                               (1 - rates.efficiency) / rates.generated)) &&
                        agrees(rates.fiducialMcFb, rates.generatorFb * rates.efficiencyError) &&
                        agrees(rates.fiducialIntegrationFb, rates.generatorErrorFb * rates.efficiency),
                        "Inconsistent uncertainties for " + sampleId);
            }
            return rates;
        }
    }
    throw std::runtime_error("Missing sample " + sampleId + " in " + path.string());
}

Histograms makeHistograms(TTree& tree, const Observable& obs, const Sample& sample,
                          const Rates& rates, std::ostream& summary)
{
    const std::string name = std::string(obs.branch) + "_" + sample.id;
    const std::string unit = obs.unit;
    const std::string xLabel = std::string(obs.label) +
                              (unit.empty() ? "" : " [" + unit + "]");
    const std::string densityLabel = std::string("Normalized density") +
                                    (unit.empty() ? "" : " [GeV^{-1}]");
    const std::string xsecLabel = unit.empty() ? "d#sigma_{fid}/d|#Delta y_{jj}| [fb]"
                                              : "d#sigma_{fid}/dX [fb/GeV]";
    auto raw = std::make_unique<TH1D>((name + "_raw").c_str(), "",
                                     obs.bins, obs.low, obs.high);
    raw->SetDirectory(nullptr);
    raw->Sumw2();
    raw->GetXaxis()->SetTitle(xLabel.c_str());
    raw->GetYaxis()->SetTitle("Selected events / bin");

    double value = 0;
    require(tree.SetBranchAddress(obs.branch, &value) == TTree::kMatch,
            "Missing or incompatible Double_t branch for " + name);
    auto* branch = tree.GetBranch(obs.branch);
    for (Long64_t entry = 0; entry < rates.selected; ++entry) {
        require(branch->GetEntry(entry) > 0 &&
                std::isfinite(value), "Unreadable or nonfinite entry in " + name +
                                      " at index " + std::to_string(entry));
        raw->Fill(value);
    }
    tree.ResetBranchAddresses();

    const double underflow = raw->GetBinContent(0);
    const double overflow = raw->GetBinContent(obs.bins + 1);
    const double count = raw->Integral();
    if (underflow != 0 || overflow != 0 || count != rates.selected ||
        raw->GetEntries() != rates.selected) {
        std::ostringstream error;
        error << name << " entries=" << raw->GetEntries() << " in-range=" << count
              << " expected=" << rates.selected << " underflow=" << underflow
              << " overflow=" << overflow << ". Check binning and inputs.";
        throw std::runtime_error(error.str());
    }

    auto normalized = std::unique_ptr<TH1D>(
        static_cast<TH1D*>(raw->Clone((name + "_normalized").c_str())));
    auto differential = std::unique_ptr<TH1D>(
        static_cast<TH1D*>(raw->Clone((name + "_differential").c_str())));
    normalized->SetDirectory(nullptr);
    differential->SetDirectory(nullptr);
    normalized->GetYaxis()->SetTitle(densityLabel.c_str());
    differential->GetYaxis()->SetTitle(xsecLabel.c_str());
    normalized->Scale(1.0 / count, "width");
    differential->Scale(rates.generatorFb / rates.generated, "width");

    const double normIntegral = normalized->Integral("width");
    const double xsecIntegral = differential->Integral("width");
    // Allow relative rounding up to 1e-8 in the independently exported rate.
    const bool normOk = std::abs(normIntegral - 1.0) <= 1e-12;
    const bool xsecOk = std::abs(xsecIntegral - rates.fiducialFb) <=
                        1e-8 * rates.fiducialFb;
    require(normOk && xsecOk, "Integral check failed for " + name);

    summary << obs.branch << ',' << sample.id << ',' << obs.unit << ',' << obs.bins
            << ',' << obs.low << ',' << obs.high << ',' << raw->GetEntries()
            << ',' << underflow << ',' << overflow << ',' << raw->GetMean()
            << ',' << raw->GetStdDev() << ',' << normIntegral << ',' << xsecIntegral
            << ',' << rates.fiducialFb << ',' << normOk << ',' << xsecOk << '\n';
    return {std::move(raw), std::move(normalized), std::move(differential)};
}

void drawComparison(const fs::path& stem, const std::vector<Sample>& samples,
                    const std::vector<Histograms>& histograms, bool differential,
                    bool fourSample, bool scan, double viewHigh = 0.0)
{
    TCanvas canvas("comparison", "", 880, 660);
    canvas.SetMargin(0.15, 0.045, 0.13, 0.085);
    canvas.SetTicks(1, 1);
    TLegend legend(scan ? 0.39 : fourSample ? 0.52 : 0.72,
                   scan ? 0.72 : 0.74, 0.94, 0.89);
    if (scan)
        legend.SetNColumns(3);
    legend.SetBorderSize(0);
    legend.SetFillStyle(0);
    if (fourSample && !scan)
        legend.SetNColumns(2);

    std::vector<TH1D*> series;
    double top = 0.0;
    for (std::size_t i = 0; i < samples.size(); ++i) {
        auto* hist = differential ? histograms[i].differential.get()
                                  : histograms[i].normalized.get();
        hist->SetStats(false);
        hist->SetLineColor(samples[i].color);
        hist->SetMarkerColor(samples[i].color);
        hist->SetMarkerStyle(scan ? samples[i].marker : 20 + i % 4);
        hist->SetMarkerSize(0.75);
        hist->SetLineWidth(2);
        hist->GetYaxis()->SetTitleOffset(1.5);
        for (int bin = 1; bin <= hist->GetNbinsX(); ++bin) {
            if (viewHigh > 0.0 && hist->GetBinLowEdge(bin) >= viewHigh)
                break;
            top = std::max(top, hist->GetBinContent(bin) + hist->GetBinError(bin));
        }
        series.push_back(hist);
        legend.AddEntry(hist, samples[i].label, "lep");
    }

    // The frame controls the visible range without changing histogram bins or integrals.
    auto* axis = series.front()->GetXaxis();
    auto* frame = canvas.DrawFrame(axis->GetXmin(), 0.0,
                                   viewHigh > 0.0 ? viewHigh : axis->GetXmax(), (scan ? 1.44 : 1.28) * top);
    frame->GetXaxis()->SetTitle(axis->GetTitle());
    frame->GetYaxis()->SetTitle(series.front()->GetYaxis()->GetTitle());
    frame->GetYaxis()->SetTitleOffset(1.5);
    for (auto* hist : series)
        hist->Draw("E1 SAME");
    legend.Draw();

    TLatex label;
    label.SetNDC();
    label.SetTextFont(42);
    label.SetTextSize(0.034);
    label.DrawLatex(0.15, 0.94, (fourSample || scan) ? "Preliminary particle-level comparison"
                                         : "Preliminary particle-level results");
    for (const char* extension : {".pdf", ".png"})
        canvas.SaveAs((stem.string() + extension).c_str());
}
struct CutStage {
    std::string label;
    std::vector<Long64_t> counts;
};

std::vector<CutStage> loadCutflow(const fs::path& path, const std::vector<Sample>& samples,
                                 const std::vector<Rates>& rates)
{
    std::ifstream input(path);
    std::string line;
    require(static_cast<bool>(std::getline(input, line)), "Cannot read " + path.string());
    const auto header = splitCsv(line);
    std::vector<std::size_t> columns;
    for (const auto& sample : samples) {
        if (sample.mass == 0)
            break;
        const auto column = std::find(header.begin(), header.end(), std::string(sample.id) + " events");
        require(column != header.end(), "Missing cutflow column for " + std::string(sample.id));
        columns.push_back(column - header.begin());
    }

    std::vector<CutStage> stages;
    while (std::getline(input, line)) {
        const auto fields = splitCsv(line);
        CutStage stage{fields.at(0), {}};
        for (std::size_t i = 0; i < columns.size(); ++i) {
            const auto count = std::stoll(fields.at(columns[i]));
            require(stages.empty() ? count == rates[i].generated
                                   : count >= 0 && count <= stages.back().counts[i],
                    "Invalid cumulative count for " + std::string(samples[i].id) + " at " + stage.label);
            stage.counts.push_back(count);
        }
        stages.push_back(std::move(stage));
    }
    require(stages.size() >= 2 && stages.front().label == "Generated", "Incomplete GM cutflow");
    for (std::size_t i = 0; i < columns.size(); ++i)
        require(stages.back().counts[i] == rates[i].selected,
                "Cutflow final count differs for " + std::string(samples[i].id));
    return stages;
}

void stylePublicationCanvas(TCanvas& canvas, double bottom = 0.15)
{
    canvas.SetFillColor(kWhite);
    canvas.SetFrameFillColor(kWhite);
    canvas.SetMargin(0.17, 0.055, bottom, 0.25);
    canvas.SetTicks(1, 1);
}

void stylePublicationAxes(TH1& frame)
{
    for (auto* axis : {frame.GetXaxis(), frame.GetYaxis()}) {
        axis->SetTitleFont(42);
        axis->SetLabelFont(42);
        axis->SetTitleSize(0.036);
        axis->SetLabelSize(0.030);
    }
    frame.GetXaxis()->SetTitleOffset(1.40);
    frame.GetYaxis()->SetTitleOffset(1.75);
}

void savePublicationCanvas(TCanvas& canvas, const fs::path& stem)
{
    TLatex label;
    label.SetNDC();
    label.SetTextFont(42);
    label.SetTextSize(0.029);
    label.DrawLatex(0.17, 0.953, "pp collisions, #sqrt{s} = 13 TeV");
    label.DrawLatex(0.17, 0.910, "Preliminary particle-level analysis");
    label.SetTextAlign(31);
    label.DrawLatex(0.945, 0.953, "GM benchmarks: sin(#theta_{H}) = 0.1");
    canvas.SaveAs((stem.string() + ".pdf").c_str());
    canvas.SetCanvasSize(2 * canvas.GetWw(), 2 * canvas.GetWh());
    canvas.Modified();
    canvas.Update();
    canvas.SaveAs((stem.string() + ".png").c_str());
}

int publicationColor(std::size_t sample)
{
    static const int colors[]{
        TColor::GetColor("#00659F"), TColor::GetColor("#AE4400"),
        TColor::GetColor("#007C5D"), TColor::GetColor("#995383"),
        TColor::GetColor("#805700"), kBlack, TColor::GetColor("#36799D"),
    };
    return colors[sample];
}

void drawPublicationComparison(const fs::path& stem, const Observable& obs,
                               const std::vector<Sample>& samples,
                               const std::vector<Histograms>& histograms, bool differential,
                               bool logarithmic = false, double viewHigh = 0.0)
{
    TCanvas canvas("publication_comparison", "", 1200, 850);
    canvas.SetCanvasSize(1200, 850);
    stylePublicationCanvas(canvas);
    canvas.SetLogy(logarithmic);
    TLegend legend(0.17, 0.754, 0.945, 0.886);
    legend.SetNColumns(3);
    legend.SetBorderSize(0);
    legend.SetFillStyle(0);
    legend.SetTextFont(42);
    legend.SetTextSize(0.023);
    double top = 0.0;
    double smallest = std::numeric_limits<double>::infinity();
    std::vector<TH1D*> series;
    const Style_t lineStyles[]{1, 2, 4, 2, 4, 1, 2};
    for (std::size_t i = 0; i < samples.size(); ++i) {
        auto* hist = differential ? histograms[i].differential.get() : histograms[i].normalized.get();
        hist->SetStats(false);
        hist->SetLineColor(publicationColor(i));
        hist->SetLineStyle(lineStyles[i]);
        hist->SetLineWidth(3);
        hist->SetMarkerColor(publicationColor(i));
        hist->SetMarkerStyle(samples[i].marker);
        hist->SetMarkerSize(0.85);
        for (int bin = 1; bin <= hist->GetNbinsX(); ++bin) {
            if (viewHigh > 0.0 && hist->GetBinLowEdge(bin) >= viewHigh)
                break;
            const double y = hist->GetBinContent(bin);
            top = std::max(top, y + hist->GetBinError(bin));
            if (y > 0.0)
                smallest = std::min(smallest, y);
        }
        series.push_back(hist);
        legend.AddEntry(hist, samples[i].label, "lp");
    }
    require(top > 0.0 && std::isfinite(smallest), "No positive bins for " + stem.string());
    auto* axis = series.front()->GetXaxis();
    auto* frame = canvas.DrawFrame(axis->GetXmin(), logarithmic ? 0.5 * smallest : 0.0,
                                   viewHigh > 0.0 ? viewHigh : axis->GetXmax(),
                                   top * (logarithmic ? 1.8 : 1.12));
    frame->GetXaxis()->SetTitle(axis->GetTitle());
    const char* yTitle = series.front()->GetYaxis()->GetTitle();
    if (differential)
        yTitle = std::string(obs.branch) == "mll" ? "d#sigma_{fid}/dm_{ll} [fb/GeV]"
                                                  : "d#sigma_{fid}/dp_{T}^{lead} [fb/GeV]";
    frame->GetYaxis()->SetTitle(yTitle);
    stylePublicationAxes(*frame);
    for (auto* hist : series) {
        if (logarithmic) {
            // Draw only the positive step segments. A zero bin has no log coordinate.
            TLine step;
            step.SetLineColor(hist->GetLineColor());
            step.SetLineStyle(hist->GetLineStyle());
            step.SetLineWidth(hist->GetLineWidth());
            for (int bin = 1; bin <= hist->GetNbinsX(); ++bin) {
                const double y = hist->GetBinContent(bin);
                if (y <= 0.0)
                    continue;
                const double low = hist->GetBinLowEdge(bin);
                const double high = hist->GetBinLowEdge(bin + 1);
                step.DrawLine(low, y, high, y);
                if (bin > 1 && hist->GetBinContent(bin - 1) > 0.0)
                    step.DrawLine(low, hist->GetBinContent(bin - 1), low, y);
            }
        } else {
            hist->Draw("HIST SAME");
        }
        hist->Draw("E1 X0 SAME");
    }
    legend.Draw();
    savePublicationCanvas(canvas, stem);
}

void saveScanCanvas(TCanvas& canvas, const fs::path& stem)
{
    TLatex label;
    label.SetNDC();
    label.SetTextFont(42);
    label.SetTextSize(0.034);
    label.DrawLatex(0.15, 0.94, "Preliminary particle-level comparison");
    for (const char* extension : {".pdf", ".png"})
        canvas.SaveAs((stem.string() + extension).c_str());
}

void drawMassSummary(const fs::path& stem, const std::vector<Sample>& samples,
                     const std::vector<Rates>& rates, const char* axisTitle,
                     double Rates::*value, double Rates::*error, const char* errorLabel,
                     double scale = 1.0, double Rates::*integrationError = nullptr,
                     bool publication = false)
{
    TCanvas canvas("mass_summary", "", 880, 660);
    canvas.SetMargin(0.15, 0.045, 0.13, 0.085);
    canvas.SetTicks(1, 1);
    if (publication) {
        canvas.SetCanvasSize(1200, 850);
        stylePublicationCanvas(canvas);
    }
    TGraphErrors primary;
    TLine integration;
    TGraph points;
    double top = 0;
    for (std::size_t i = 0; i < samples.size() && samples[i].mass != 0; ++i) {
        const auto& rate = rates[i];
        const double mass = samples[i].mass;
        const double y = scale * (rate.*value);
        const double e = scale * (rate.*error);
        const double other = integrationError ? rate.*integrationError : 0;
        primary.SetPoint(i, mass, y);
        primary.SetPointError(i, 0, e);
        points.SetPoint(i, mass, y);
        top = std::max(top, y + std::max(e, other));
    }
    auto* frame = canvas.DrawFrame(100, 0, 800, top * 1.2);
    frame->GetXaxis()->SetTitle("m_{5} [GeV]");
    frame->GetYaxis()->SetTitle(axisTitle);
    frame->GetYaxis()->SetTitleOffset(1.5);
    primary.SetLineWidth(publication ? 3 : 2);
    primary.SetMarkerSize(0);
    primary.Draw(publication ? "P SAME" : "PZ SAME");
    if (!publication) {
        points.SetMarkerStyle(20);
        points.Draw("P SAME");
    }
    if (integrationError) {
        integration.SetLineColor(TColor::GetColor("#D55E00"));
        integration.SetLineWidth(publication ? 3 : 2);
        // Wide caps keep sub-pixel integration errors visible at the nominal mass.
        for (int i = 0; i < points.GetN(); ++i) {
            const double x = points.GetPointX(i);
            const double y = points.GetPointY(i);
            const double e = rates[i].*integrationError;
            integration.DrawLine(x, y - e, x, y + e);
            integration.DrawLine(x - 9, y - e, x + 9, y - e);
            integration.DrawLine(x - 9, y + e, x + 9, y + e);
        }
    }
    if (publication) {
        stylePublicationAxes(*frame);
        for (int i = 0; i < points.GetN(); ++i) {
            TMarker marker;
            marker.SetMarkerStyle(samples[i].marker);
            marker.SetMarkerColor(publicationColor(i));
            marker.SetMarkerSize(1.9);
            marker.DrawMarker(points.GetPointX(i), points.GetPointY(i));
        }
    }
    TLegend legend(publication ? 0.17 : 0.57, publication ? 0.765 : 0.75, 0.94, 0.89);
    if (publication) {
        legend.SetNColumns(integrationError ? 2 : 1);
        legend.SetTextFont(42);
        legend.SetTextSize(0.025);
    }
    legend.SetBorderSize(0);
    legend.SetFillStyle(0);
    legend.AddEntry(&primary, errorLabel, publication ? "e" : "l");
    TGraphErrors integrationKey;
    if (integrationError) {
        if (publication) {
            integrationKey.SetLineColor(integration.GetLineColor());
            integrationKey.SetLineWidth(integration.GetLineWidth());
            legend.AddEntry(&integrationKey, "Propagated generator integration", "e");
        } else {
            legend.AddEntry(&integration, "Propagated generator integration", "l");
        }
    }
    legend.Draw();
    if (publication)
        savePublicationCanvas(canvas, stem);
    else
        saveScanCanvas(canvas, stem);
}

void writeScanSummaries(const fs::path& output, const std::vector<Sample>& samples,
                        const std::vector<Rates>& rates, const std::vector<CutStage>& stages,
                        bool publication = false)
{
    std::ofstream masses(output / "mass_summary.csv"), cutflow(output / "cutflow_summary.csv");
    masses << std::setprecision(16)
           << "sample,mass_gev,generated,selected,generator_fb,generator_integration_error_fb,"
              "efficiency,efficiency_mc_stat,fiducial_fb,fiducial_mc_stat_fb,fiducial_integration_error_fb\n";
    cutflow << std::setprecision(16) << "sample,mass_gev,stage,events,efficiency,efficiency_mc_stat\n";
    drawMassSummary(output / "generator_cross_section", samples, rates, "#sigma_{gen} [fb]",
                    &Rates::generatorFb, &Rates::generatorErrorFb, "Generator integration", 1., nullptr, publication);
    drawMassSummary(output / "selection_efficiency", samples, rates, "Selection efficiency [%]",
                    &Rates::efficiency, &Rates::efficiencyError, "Binomial MC selection", 100., nullptr, publication);
    drawMassSummary(output / "fiducial_cross_section", samples, rates, "#sigma_{fid} [fb]",
                    &Rates::fiducialFb, &Rates::fiducialMcFb, "Binomial MC selection",
                    1., &Rates::fiducialIntegrationFb, publication);

    TCanvas canvas("cutflow_summary", "", 1200, 720);
    canvas.SetMargin(0.12, 0.045, 0.21, 0.085);
    canvas.SetTicks(1, 1);
    if (publication) {
        canvas.SetCanvasSize(1300, 900);
        stylePublicationCanvas(canvas, 0.24);
    }
    const int n = stages.size();
    TH1D frame("cutflow_frame", "", n, 0, n);
    frame.SetDirectory(nullptr);
    frame.SetStats(false);
    frame.SetMinimum(0);
    frame.SetMaximum(123);
    frame.GetYaxis()->SetTitle("Cumulative selection efficiency [%]");
    frame.GetXaxis()->SetLabelSize(0.032);
    const std::map<std::string, const char*> cutLabels{
        {"mll > 20", "m_{ll} > 20 GeV"}, {"MET > 30", "E_{T}^{miss} > 30 GeV"},
        {"mjj > 500", "m_{jj} > 500 GeV"}, {"|dy_jj| > 2", "|#Delta y_{jj}| > 2"},
        {"Jet pT", "Tagging jet p_{T}"}, {">= 2 jets", "#geq 2 jets"},
    };
    for (int j = 0; j < n; ++j) {
        const auto label = cutLabels.find(stages[j].label);
        frame.GetXaxis()->SetBinLabel(j + 1, publication && label != cutLabels.end()
            ? label->second : stages[j].label.c_str());
    }
    frame.LabelsOption("v", "X");
    if (publication) {
        frame.SetMaximum(105);
        stylePublicationAxes(frame);
        frame.GetXaxis()->SetLabelSize(0.024);
    }
    frame.Draw("AXIS");
    TLegend legend(publication ? 0.17 : 0.34, publication ? 0.77 : 0.82, 0.95, publication ? 0.89 : 0.90);
    if (publication) {
        legend.SetTextSize(0.024);
        legend.SetTextFont(42);
    }
    legend.SetNColumns(5);
    legend.SetBorderSize(0);
    legend.SetFillStyle(0);
    std::vector<std::unique_ptr<TGraphErrors>> graphs;
    for (std::size_t i = 0; i < stages.front().counts.size(); ++i) {
        const auto& sample = samples[i];
        const auto& rate = rates[i];
        masses << sample.id << ',' << sample.mass << ',' << rate.generated << ',' << rate.selected
               << ',' << rate.generatorFb << ',' << rate.generatorErrorFb << ',' << rate.efficiency
               << ',' << rate.efficiencyError << ',' << rate.fiducialFb << ',' << rate.fiducialMcFb
               << ',' << rate.fiducialIntegrationFb << '\n';
        auto graph = std::make_unique<TGraphErrors>(n);
        for (int j = 0; j < n; ++j) {
            const auto count = stages[j].counts[i];
            const double a = double(count) / rate.generated;
            const double e = std::sqrt(a * (1 - a) / rate.generated);
            cutflow << sample.id << ',' << sample.mass << ',' << stages[j].label
                    << ',' << count << ',' << a << ',' << e << '\n';
            graph->SetPoint(j, j + 0.5 + 0.13 * (double(i) - 2.), 100 * a);
            graph->SetPointError(j, 0, 100 * e);
        }
        graph->SetMarkerStyle(sample.marker);
        graph->SetMarkerColor(sample.color);
        graph->SetLineColor(sample.color);
        if (publication) {
            graph->SetLineColor(publicationColor(i));
            graph->SetMarkerColor(publicationColor(i));
            graph->SetLineWidth(3);
        }
        graph->Draw("P SAME");
        legend.AddEntry(graph.get(), sample.label, publication ? "pe" : "p");
        graphs.push_back(std::move(graph));
    }
    legend.Draw();
    if (publication)
        savePublicationCanvas(canvas, output / "cumulative_selection_efficiency");
    else
        saveScanCanvas(canvas, output / "cumulative_selection_efficiency");
    masses.close();
    cutflow.close();
    require(masses && cutflow, "Cannot write scan summary CSVs");
}
} // namespace

void plot_gm_fiducial(const char* workspace = "thesis_workspace", const char* mode = "gm",
                      const char* datasets = "")
{
    const std::string selection(mode);
    const bool publication = selection == "publication";
    const bool scan = publication || selection == "gm_scan" || selection == "sm_vs_gm_scan";
    const bool withSm = publication || selection == "sm_vs_gm" || selection == "sm_vs_gm_scan";
    require(scan || withSm || selection == "gm", "Unknown plot mode: " + selection);
    const fs::path base(workspace);
    const fs::path publicResults = base / "../results";
    const fs::path output = publication ? publicResults / "publication" : base / (withSm ? "results/comparisons/" + selection
        : scan ? "results/gm/plots/mass_scan" : "results/gm/plots/automated");
    // Add a row for each additional equal-weight sample and its rates export.
    std::vector<Sample> samples{
        {"gm_150", "GM150", "samples/root/gm_150.root", "results/gm/cross_sections.csv", kBlue + 1},
        {"gm_300", "GM300", "samples/root/gm_300.root", "results/gm/cross_sections.csv", kRed + 1},
    };
    if (scan) {
        samples = {
            {"gm_150", "GM150", "samples/root/gm_150.root", "results/gm/cross_sections.csv", TColor::GetColor("#0072B2"), nullptr, 150, 20},
            {"gm_300", "GM300", "samples/root/gm_300.root", "results/gm/cross_sections.csv", TColor::GetColor("#D55E00"), nullptr, 300, 21},
            {"gm_450", "GM450", "samples/root/gm_450.root", "results/gm/cross_sections.csv", TColor::GetColor("#009E73"), nullptr, 450, 22},
            {"gm_600", "GM600", "samples/root/gm_600.root", "results/gm/cross_sections.csv", TColor::GetColor("#CC79A7"), nullptr, 600, 23},
            {"gm_750", "GM750", "samples/root/gm_750.root", "results/gm/cross_sections.csv", TColor::GetColor("#A36E00"), nullptr, 750, 33},
        };
    }
    if (withSm) {
        samples.push_back({"ew_plus", "SM EW W^{+}W^{+}jj", "samples/root/ew_plus.root",
                           "results/cross_sections.csv", kBlack, "EW +", 0, 24});
        samples.push_back({"qcd_plus", "SM QCD W^{+}W^{+}jj", "samples/root/qcd_plus.root",
                           "results/cross_sections.csv", scan ? TColor::GetColor("#529AC4") : kGreen + 2, "QCD +", 0, 25});
    }

    std::vector<Observable> binning(std::begin(observables), std::end(observables));
    if (withSm || scan) {
        for (auto& obs : binning) {
            obs.bins = obs.comparisonBins;
            obs.high = obs.comparisonHigh;
            if (scan && obs.scanBins != 0) {
                const double width = (obs.high - obs.low) / obs.bins;
                obs.bins = obs.scanBins;
                obs.high = obs.low + width * obs.bins;
            }
        }
    }

    std::ostringstream summary;
    summary << std::setprecision(15)
            << "observable,sample,unit,bins,low,high,entries,underflow,overflow,mean,stddev,"
               "normalized_integral,differential_integral_fb,expected_fiducial_fb,"
               "normalized_check_pass,differential_check_pass\n";

    std::vector<std::vector<Histograms>> results(binning.size());
    std::vector<Rates> sampleRates;
    for (const auto& sample : samples) {
        const auto rates = loadRates(base / sample.ratesPath,
                                     sample.ratesKey ? sample.ratesKey : sample.id, scan);
        sampleRates.push_back(rates);
        auto path = base / sample.rootPath;
        if (*datasets || !fs::exists(path))
            path = (*datasets ? fs::path(datasets) : publicResults / "datasets") / path.filename();
        std::unique_ptr<TFile> source(TFile::Open(path.c_str(), "READ"));
        require(source && !source->IsZombie(), "Cannot open " + path.string());
        auto* tree = source->Get<TTree>("fiducial_events");
        require(tree, "Missing fiducial_events in " + path.string());
        require(tree->GetEntries() == rates.selected,
                std::string(sample.id) + " tree entries " + std::to_string(tree->GetEntries()) +
                " differ from exported selected count " + std::to_string(rates.selected));
        for (std::size_t i = 0; i < results.size(); ++i)
            results[i].push_back(makeHistograms(*tree, binning[i], sample, rates, summary));
    }

    const auto cutflow = scan ? loadCutflow(base / "results/gm/cutflow.csv", samples, sampleRates)
                              : std::vector<CutStage>{};

    // Validate all inputs and integrals before opening the output files.
    fs::create_directories(output);
    if (publication) {
        for (std::size_t i = 0; i < binning.size(); ++i) {
            const std::string branch = binning[i].branch;
            if (branch == "lepton1_pt" || branch == "mll" || branch == "mjj")
                drawPublicationComparison(output / (branch + "_normalized"), binning[i], samples, results[i], false);
            if (branch == "mll")
                drawPublicationComparison(output / "mll_normalized_zoom_800", binning[i], samples, results[i], false, false, 800.);
            if (branch == "lepton1_pt" || branch == "mll") {
                drawPublicationComparison(output / (branch + "_differential"), binning[i], samples, results[i], true);
                drawPublicationComparison(output / (branch + "_differential_log"), binning[i], samples, results[i], true, true);
            }
        }
        writeScanSummaries(output, samples, sampleRates, cutflow, true);
        std::ofstream csv(output / "summary.csv");
        csv << summary.str();
        csv.close();
        require(static_cast<bool>(csv), "Cannot write publication summary.csv");
        return;
    }
    TFile file((output / "fiducial_histograms.root").c_str(), "RECREATE");
    require(!file.IsZombie() && file.IsWritable(), "Cannot create histogram ROOT file");
    for (std::size_t i = 0; i < results.size(); ++i) {
        const auto& obs = binning[i];
        const std::string branch = obs.branch;
        for (const bool differential : {false, true}) {
            const auto stem = output / (branch + (differential ? "_differential" : "_normalized"));
            drawComparison(stem, samples, results[i], differential, withSm, scan);
            if (withSm && !scan && obs.zoomHigh > 0.0)
                drawComparison(stem.string() + "_zoom", samples, results[i],
                               differential, withSm, scan, obs.zoomHigh);
        }
        file.cd();
        for (const auto& histograms : results[i]) {
            for (auto* hist : {histograms.raw.get(), histograms.normalized.get(),
                               histograms.differential.get()})
                require(hist->Write() > 0, std::string("Cannot write ") + hist->GetName());
        }
    }
    if (scan)
        writeScanSummaries(output, samples, sampleRates, cutflow);
    file.Close();
    require(!file.TestBit(TFile::kWriteError), "Error closing histogram ROOT file");

    std::ofstream csv(output / "summary.csv");
    csv << summary.str();
    csv.close();
    require(static_cast<bool>(csv), "Cannot write summary.csv");
    std::cout << "Validated comparison outputs: " << output << '\n';
}
