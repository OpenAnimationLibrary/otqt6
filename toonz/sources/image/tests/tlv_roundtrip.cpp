#include "tnzimage.h"
#include "tlevel_io.h"
#include "tpalette.h"
#include "tpixelcm.h"
#include "trastercm.h"
#include "ttoonzimage.h"

#include <QApplication>
#include "tiio_std.h"
#include <QFileInfo>
#include <QTemporaryDir>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool ok, const char *message) {
  if (!ok) throw std::runtime_error(message);
}

void roundTrip(bool standard) {
  QTemporaryDir dir;
  check(dir.isValid(), "Temporary directory failed");
  TFilePath::setFilePathProperties(standard, false, 2, false);
  const TFilePath path(dir.filePath("A.tlv").toStdWString());
  const TFrameId ids[] = {TFrameId(1), TFrameId(2, standard ? QString("a")
                                                            : QString("ab"))};
  {
    TPaletteP palette = new TPalette;
    TLevelWriterP writer(path);
    writer->setPalette(palette.getPointer());
    writer->setIconSize(TDimension(80, 60));
    for (const auto &id : ids) {
      TRasterCM32P raster(160, 120);
      raster->fill(TPixelCM32(1, 0, 0));
      TToonzImageP image(raster, raster->getBounds());
      image->setPalette(palette.getPointer());
      image->setDpi(72, 72);
      writer->getFrameWriter(id)->save(image);
    }
  }
  check(QFileInfo(dir.filePath("A.tpl")).size() > 0, "Palette missing");
  TLevelReaderP reader(path);
  TLevelP level = reader->loadInfo();
  check(level && level->getFrameCount() == 2, "Unexpected drawing count");
  check(level->getPalette() != nullptr, "Palette did not load");
  for (const auto &id : ids) {
    auto found = level->getTable()->find(id);
    check(found != level->end() && found->first == id, "Frame ID changed");
    TToonzImageP image = reader->getFrameReader(id)->load();
    check(image && image->getRaster()->pixels(20)[20].getInk() == 1,
          "Drawing did not reload");
    TImageP icon = reader->getFrameReader(id)->loadIcon();
    check(!!icon, "Icon did not reload");
  }
  std::cout << (standard ? "TLV14" : "TLV15") << " round trip passed\n";
}
}  // namespace

int main(int argc, char **argv) {
  QApplication app(argc, argv);
  try {
    Tiio::defineStd();
    initImageIo();
    roundTrip(true);
    roundTrip(false);
    return 0;
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
  } catch (...) {
    std::cerr << "TLV I/O exception" << std::endl;
  }
  return 1;
}
