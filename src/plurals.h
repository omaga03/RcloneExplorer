#pragma once

#include <QtCore>

// The app is in English by default. Texts with a count are written once, as
// tr("%n file(s)", nullptr, n); this turns every "(s)" into "" for one and
// "s" otherwise, so it reads "1 file" and "2 files".
class EnglishPlurals : public QTranslator {
public:
  using QTranslator::QTranslator;
  bool isEmpty() const override { return false; }
  QString translate(const char *context, const char *sourceText, const char *disambiguation,
                    int n) const override;
  static QString apply(QString text, int n);
};

// Loads UI translations from a flat JSON object file (e.g. translations/th.json).
// Keys may be "Context::sourceText" or plain "sourceText".
class FileTranslator : public QTranslator {
public:
  using QTranslator::QTranslator;
  bool loadJsonFile(const QString &path);
  bool isEmpty() const override { return mMap.isEmpty(); }
  QString translate(const char *context, const char *sourceText, const char *disambiguation,
                    int n) const override;

private:
  QHash<QString, QString> mMap;
};
