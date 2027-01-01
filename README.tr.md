# SquarePeek

Windows Gezgini için STL ve 3MF küçük resimleri ve 3B önizleme bölmesi (Windows 10/11, x64).
Parçanın gerçek boyutunu bir bakışta görün: model, ölçüleri ve tahmini baskı gramıyla bir ölçüm tablasında durur.

[English](README.md)

![SquarePeek önizleme bölmesi: ölçüm ızgarasında ölçüleri ve baskı gramıyla bir braket](docs/preview.gif)

## Özellikler

- Gezgin'in önizleme bölmesinde (`Alt+P`) **döndürülebilir 3B önizleme** (Direct3D 11). Z yukarı, model tablaya oturur.
- **Ölçüm tablası**: modelin köşesinden başlayan 10 mm ızgara, seçilen yazıcının yapı plakası, X / Y / Z ölçülü sınır
  kutusu ve seçilen yazıcının yapı hacmine göre "sığmıyor" uyarısı.
  **Yapı plakası** açıkken ızgara her plakanın çerçevesini kenarına kadar doldurur; çok tablalı tüm model görünümünde
  her plakanın kendi ızgarası olur ve plakalar arasındaki boşluklarda ızgara kalmaz.
- **Yazıcı profilleri**: önce üretici, sonra model (Creality, Bambu Lab, Prusa, Elegoo, Anycubic, QIDI, Voron).
  Aynı üreticinin aynı X/Y/Z yapı hacmine sahip modelleri tek seçenekte birleştirilir. **Özel** seçeneği 10–5000 mm
  arasında serbest X / Y / Z girmenizi sağlar. Hacimler üreticilerin yayınladığı değerlerdir; `src/printer.h` içinde.
- **Bilgi satırı**: dosya adı, üçgen/nesne sayısı, açık kenar uyarıları, tabla uyumu ve ızgara açıklaması.
- **Askıda yüzeyler** (45°'den dik), CAD tarzı **kenar çizgileri** ve **tel kafes**.
- **Birlikte aç** çubuğu: dosyayı açabilen programlar (Creality Print, FreeCAD, Cura, …) tek tıklık düğmeler olarak.
- Creality Print, OrcaSlicer ve Bambu Studio **3MF** paketleri.
- **3MF baskı tablaları**: Bambu Studio / OrcaSlicer paketlerindeki `Metadata/model_settings.config` okunur.
  Ayarlar dişlisinin solundaki **Tabla** düğmesi açılarak her seferinde tek tabla, önceki/sonraki düğmeleri ve
  tabla adı/sayısı gösterilir. Önceki/sonraki çubuğu yalnızca pakette birden fazla tabla varsa görünür; tabla
  bilgisi olmayan paketler otomatik olarak tüm model görünümünde kalır. Tabla önizlemesi kapalıyken **Yapı plakası**
  (`P`) her tablanın kendi konumunda bir yatak çerçevesi çizer ve "sığıyor" denetimi tüm çok tablalı düzenin sınır
  kutusu yerine her tabla için ayrı yapılır. Yazıcı hacmi yazısı sığıyorsa yeşil, sığmıyorsa kırmızıdır (sonuç
  renkle belirtilir; ayrıca "sığyor / sığmıyor" yazısı gösterilmez).
- **Arayüz dilleri**: İngilizce, Türkçe ve Basitleştirilmiş Çince (`zh-Hans`). Ayarlardaki **Dil** seçeneğinden
  System / English / Türkçe / 简体中文 seçilir ve tercih hatırlanır. Varsayılan olarak Windows görüntüleme dilini
  izler. `STLPREVIEW_LANG=tr|en|zh` ile zorlanabilir. Seçilen yazıcı ve özel ölçüler dahil ayarlar hatırlanır.
- **Çift tıklama değişmez**: dosya yine dilimleyicinizle açılır.

## Kurulum

[Releases](../../releases) sayfasından `SquarePeek-Setup-1.2.0.exe` indirip çalıştırın (bir kez UAC onayı).

- Kurulum imzasızdır; SmartScreen uyarırsa **Ek bilgi → Yine de çalıştır**.
- Kurulumdan sonraki ilk önizleme, Windows Defender yeni dosyaları tararken birkaç saniye sürebilir.
- Var olan küçük resim / önizleme işleyicileri (ör. Creality Print'inki) yedeklenir, kaldırmada geri yüklenir.
- Kaldırma: **Ayarlar → Uygulamalar → Yüklü uygulamalar**.

## Kısayollar

Önizlemeye bir kez tıklayıp `H` tuşuna basınca liste bölmede görünür: sol sürükle döndür, sağ/orta sürükle kaydır,
tekerlek yakınlaştır, çift tık sıfırla, `0`–`6` hazır görünümler, `G` ızgara, `B` ölçüler, `P` tabla, `O` askıda
yüzeyler, `E` / `W` kenar / tel kafes, `R` otomatik döndürme, `I` / `A` bilgi / birlikte aç, `Enter` varsayılan
programla aç, `C` ölçüyü kopyala.

## Bilinen sınırlamalar

- Tabla önizlemesi dilimleyicinin isteğe bağlı `Metadata/model_settings.config` bilgisine dayanır; bu bilgiyi
  içermeyen diğer 3MF paketleri tek birleşik model olarak gösterilir.

## Derleme ve teknik ayrıntılar

Derleme, geliştirici kurulumu ve kayıt defteri ayrıntıları için [İngilizce README](README.md).

## Lisans

MIT, bkz. [LICENSE](LICENSE). [DMarkovIT/thumbnail-stl](https://github.com/DMarkovIT/thumbnail-stl) (MIT) tabanlıdır.
