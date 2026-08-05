# Time Gate Development Rules

## 仕様書優先

- 実装前に必ず docs/PLUGIN_SPEC.md を読む
- docs/PLUGIN_SPEC.mdを、このプロジェクトにおける実装仕様の正本とする
- ユーザーから仕様変更を指示された場合は、必ず先にdocs/PLUGIN_SPEC.mdを更新し、その後で実装を変更する
- 仕様書と実装が矛盾する場合は、実装を勝手に正当化せず報告する
- 「未決事項」と書かれている機能は、推測で実装しない
- 不明点を独自判断で機能追加しない

## 開発の進め方

- 作業は小さな単位に分ける
- 原則として一度に1つの開発目的だけを扱う
- 変更前に、今回変更するファイルと目的を説明する
- 変更後は毎回CMake構成とビルドを実行する
- ビルド成功後は、生成物の場所を明記する
- Ableton Liveで確認が必要な場合は、非エンジニアにも分かる具体的な確認手順を示す
- エラーを省略せず、実行したコマンドと結果を報告する
- 関係のないリファクタリングを同時に行わない
- commitまたはpushは、ユーザーから明示的に指示されるまで行わない

## 技術方針

- Windows x64
- C++17以上
- JUCE
- CMake
- VST3
- Visual Studio 2022
- 初期ターゲットはVST3のみ
- Projucerには依存しない
- パラメータ管理にはAudioProcessorValueTreeStateを使う
- DSPの状態遷移はenum classなどで明示する
- ARMED、OPEN、LOCKOUT以外の主状態を勝手に追加しない
- processBlock内では、動的メモリ確保、ファイルアクセス、ロック、待機、コンソール出力を行わない
- DSPはサンプルレートに依存しない時間計算を行う
- ビルド生成物やIDE生成ファイルをソース管理に含めない
- パラメータIDは、一度公開した後は不用意に変更しない
- UIに仕様外のコントロール、メーター、プリセット機能などを追加しない

## ローカル開発環境

このPCでは通常PATH上にcmake.exeがないことを記録してください。

Visual Studio 2022同梱CMakeの確認済みパス:

C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe

確認済みバージョン:

3.31.6-msvc6

通常の cmake コマンドが見つからない場合は、インストールやPATH変更をせず、この実行ファイルを使用すること。

Visual Studio 2022 Community:

C:\Program Files\Microsoft Visual Studio\2022\Community

MSVC:

14.44.35207

Windows SDK:

10.0.26100.0
10.0.22621.0

ビルド対象はx64とする。

## ユーザーへの説明

- ユーザーは非エンジニアである
- 回答と作業報告は日本語で行う
- 一度に大量の後続手順を提示しない
- 次に行う操作を2～3ステップ以内で具体的に説明する
- 専門用語を使う場合は短く意味を補足する
- 成功したことと未確認のことを明確に分ける
