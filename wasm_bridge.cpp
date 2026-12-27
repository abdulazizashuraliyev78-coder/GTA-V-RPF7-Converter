#include <emscripten/bind.h>
#include <rpflib/archives/rpf7.h>
#include <filesystem>
#include <string>
#include <vector>
using namespace emscripten;
using namespace rpflib;
class Bridge {
public:
 std::string inspect(const std::string& path) {
  try { auto a=RPF7Archive::OpenArchive(path); auto v=a->GetEntryList(); std::string out;
   for (auto &s:v) { out += s; out += "\\n"; } a->CloseArchive(); return out;
  } catch (...) { return "ERROR: RPF7 faylni ochib bo'lmadi"; }
 }
 bool extract(const std::string& archive,const std::string& entry,const std::string& dest) {
  try { auto a=RPF7Archive::OpenArchive(archive); bool ok=a->SaveEntryToPath(entry,dest); a->CloseArchive(); return ok; } catch (...) { return false; }
 }
};
EMSCRIPTEN_BINDINGS(rpf_module) { class_<Bridge>("Bridge").constructor<>().function("inspect",&Bridge::inspect).function("extract",&Bridge::extract); }
