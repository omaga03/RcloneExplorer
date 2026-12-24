#include "plurals.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

QString EnglishPlurals::apply(QString text, int n) {
  return text.replace(QStringLiteral("(s)"), n == 1 ? QString() : QStringLiteral("s"));
}

QString EnglishPlurals::translate(const char *, const char *sourceText, const char *,
                                  int n) const {
  if (n < 0 || !sourceText || !strstr(sourceText, "(s)")) {
    return QString(); // not a count: the text as written
  }
  return apply(QString::fromUtf8(sourceText), n);
}

bool FileTranslator::loadJsonFile(const QString &path) {
  mMap.clear();
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) {
    return false;
  }
  QJsonParseError err;
  const QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &err);
  if (err.error != QJsonParseError::NoError || !doc.isObject()) {
    return false;
  }
  const QJsonObject obj = doc.object();
  for (auto it = obj.constBegin(); it != obj.constEnd(); ++it) {
    if (it.value().isString()) {
      const QString val = it.value().toString();
      if (!val.isEmpty()) {
        mMap.insert(it.key(), val);
      }
    }
  }
  return !mMap.isEmpty();
}

QString FileTranslator::translate(const char *context, const char *sourceText, const char *,
                                  int) const {
  if (!sourceText || mMap.isEmpty()) {
    return QString();
  }
  const QString src = QString::fromUtf8(sourceText);
  if (context && *context) {
    const QString key = QString::fromUtf8(context) + QStringLiteral("::") + src;
    const auto it = mMap.constFind(key);
    if (it != mMap.constEnd()) {
      return it.value();
    }
  }
  const auto it = mMap.constFind(src);
  if (it != mMap.constEnd()) {
    return it.value();
  }
  return QString();
}
