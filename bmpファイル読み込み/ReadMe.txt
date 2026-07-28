=== BMP変換ヘッダーファイル ===

このヘッダーファイルは、16色BMP画像を Visual Studio のコンソール画面で表示できるデータに変換するためのライブラリです。
BMP画像の各ピクセルの色情報をコンソールの16色パレットに対応する色番号へ変換し、CHAR_INFO を用いた描画処理で利用できる形式にします。

主な機能
・16色BMPファイルの読み込み
・BMPの色情報をコンソールの16色パレットへ変換
・CHAR_INFO バッファに描画できるデータへ変換
・Windowsコンソール（Visual Studio）での高速描画に対応

環境開発
・Visual Studio
・Windows API (windows.h)
・C++