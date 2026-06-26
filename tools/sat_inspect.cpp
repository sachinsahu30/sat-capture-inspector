#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

#include "sat/archive.hpp"
#include "sat/catalog.hpp"
#include "sat/recovery.hpp"
#include "sat/report.hpp"

namespace {

std::vector<uint8_t> ReadFile(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return {};
  return std::vector<uint8_t>(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

void Usage(const char* program) {
  std::cerr << "usage: " << program << " <archive.satx> [--summary|--catalog|--report|--recover]\n";
}

int Main(int argc, char** argv) {
  if (argc < 2 || argc > 3) { Usage(argv[0]); return 2; }
  std::string mode = argc == 3 ? argv[2] : "--summary";
  std::vector<uint8_t> bytes = ReadFile(argv[1]);
  if (bytes.empty()) { std::cerr << "unable to read archive: " << argv[1] << "\n"; return 1; }
  sat::ArchiveParser parser;
  sat::SignalArchive archive = parser.parse(bytes.data(), bytes.size());
  sat::CatalogBuilder catalogs;
  sat::Catalog catalog = catalogs.build(archive);
  if (mode == "--summary") {
    std::cout << "version: " << archive.version << "\n";
    std::cout << "channels: " << archive.channels.size() << "\n";
    std::cout << "samples: " << archive.samples.size() << "\n";
    std::cout << "notes: " << archive.notes.size() << "\n";
    std::cout << "digest: " << archive.digest << "\n";
    return 0;
  }
  if (mode == "--catalog") {
    for (const sat::CatalogEntry& entry : catalog.entries) {
      std::cout << entry.channel_id << " " << entry.name << " [" << entry.unit << "] samples=" << entry.sample_count << " bytes=" << entry.byte_count << "\n";
    }
    return 0;
  }
  if (mode == "--report") {
    sat::ReportBuilder reports;
    std::cout << reports.renderText(reports.build(archive, catalog));
    return 0;
  }
  if (mode == "--recover") {
    sat::RecoveryScanner scanner;
    sat::RecoveryPlan plan = scanner.inspect(bytes.data(), bytes.size(), archive);
    std::cout << "hints: " << plan.hints.size() << "\n";
    std::cout << "synthetic samples: " << scanner.synthesize(plan, archive).size() << "\n";
    std::cout << "digest: " << plan.digest << "\n";
    return 0;
  }
  Usage(argv[0]);
  return 2;
}

}  // namespace

int main(int argc, char** argv) { return Main(argc, argv); }
