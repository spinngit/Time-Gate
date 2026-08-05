# Time Gate Plugin Specification

- 文書状態: Draft 0.2
- プラグイン名: Time Gate
- 対象: Windows x64 / VST3 / Ableton Live
- 実装技術: C++ / JUCE / CMake
- この文書が実装仕様の正本であること

## 1. 概要

Time Gateは、入力レベルがThreshold以上になった瞬間に一定時間だけ音を通し、その後、一定時間強制的にWet信号をミュートするゲートエフェクトである。

内部の主状態は、以下の3つだけとする。

- ARMED
- OPEN
- LOCKOUT

## 2. 初期開発範囲

初期版は以下に限定する。

- Windows x64
- VST3オーディオエフェクト
- Ableton Liveで動作確認
- 1画面のシンプルなUI
- メイン音声入力とメイン音声出力
- AudioProcessorValueTreeStateによるパラメータ管理

初期版では以下を実装しない。

- AU
- AAX
- Standalone版
- MIDI入出力
- サイドチェイン
- プリセットブラウザー
- 独自プリセット管理
- 入出力メーター
- 波形表示
- 仕様にない追加コントロール

## 3. UI仕様

初期版のUIには、以下の5つだけを配置する。

- Threshold (L)
- Open Time (t1)
- Lockout Time (t2)
- Dry/Wet
- Trigger Mode

Threshold、Open Time、Lockout Time、Dry/Wetはロータリーノブとする。

Trigger Modeは以下の2択とする。

- SHOT
- RETRIG

トグルボタンまたはコンボボックスで実装できる。

初期版では、これ以外の機能やUIを追加しない。

## 4. パラメータ仕様

以下を表として記載する。

| パラメータ | パラメータID候補 | 範囲 | 初期値 | 備考 |
| --- | --- | --- | --- | --- |
| Threshold (L) | threshold | -60.0～0.0 dB | -18.0 dB |  |
| Open Time (t1) | openTime | 0.00～4.00秒 | 0.50秒 |  |
| Lockout Time (t2) | lockoutTime | 0.00～4.00秒 | 0.50秒 |  |
| Dry/Wet | dryWet | 0～100% | 100% | リニアクロスフェード |
| Trigger Mode | triggerMode | SHOT / RETRIG | SHOT |  |

パラメータIDは、正式実装前に確定し、以後は不用意に変更しないこととする。

## 5. 状態仕様

### ARMED

トリガーを待つ状態。

Thresholdを下から上へ超えたことが検出された場合、OPENへ移行する。

### OPEN

Wet信号を出力する状態。

Open Timeが終了したらLOCKOUTへ移行する。

OPEN中に発生した新しいThreshold交差をどう扱うかについては、ユーザー指定のない動作を推測せず、現時点では「OPEN時間を延長または再開始しない」と明記する。

### LOCKOUT

Wet信号を強制的にデジタルゼロにする状態。

Lockout Time中は通常のThreshold交差によってOPENへ移行しない。

## 6. Trigger Mode

### SHOT

- 入力がThresholdを下から上へ超えた瞬間だけトリガーする
- OPEN終了後はLOCKOUTへ移行する
- LOCKOUT終了後も、入力がThreshold以上のままであれば再トリガーしない
- 一度入力がThreshold未満まで下がり、その後再びThresholdを超えたときに再トリガーする

### RETRIG

- 入力がThresholdを下から上へ超えた瞬間にOPENする
- OPEN終了後はLOCKOUTへ移行する
- LOCKOUT終了時点で入力レベルがThreshold以上なら、即座に次のOPENを開始する
- LOCKOUT終了時点でThreshold未満なら、ARMEDへ戻る

## 7. 音声仕様

- OPEN中のみWet信号を出力する
- ARMED中のWet信号は完全なデジタルゼロ
- LOCKOUT中のWet信号は完全なデジタルゼロ
- Dry信号は常に入力信号をそのまま使用する
- DryとWetを単純加算しない

Dry/Wet値を0.0～1.0のmとした場合、出力は概念上以下とする。

Output = Dry × (1.0 - m) + Wet × m

以下も明記する。

- Dry/Wetが0%なら、状態にかかわらずDry入力を出力する
- Dry/Wetが100%でARMEDまたはLOCKOUTなら、出力はデジタルゼロになる
- Wet信号は入力信号にゲート用エンベロープを乗算したものとする
- 初期版では追加ゲインや自動メイクアップゲインを持たない

## 8. フェード仕様

クリックノイズ防止のため、内部固定のフェードを使用する。

- フェードイン: 2 ms
- フェードアウト: 2 ms
- UIには表示しない
- フェード時間はOpen Timeの中に含める
- Open Timeが4 ms未満の場合は、フェードインとフェードアウトをOpen Time内に収めるため自動的に短縮する
- フェードカーブの種類は、初期版ではリニア振幅フェードを第一候補とする
- 正確なサンプル丸め方法はDSP実装前に確定する

Open Timeが短い場合の基本方針として、フェードインとフェードアウトを原則同じ長さにし、それぞれ最大2 ms、かつOpen Timeの半分以下とすることとする。

## 9. リアルタイム処理

- DSPはリアルタイムセーフにする
- processBlock内で動的メモリ確保を行わない
- processBlock内でファイルアクセスを行わない
- processBlock内でロックや待機を行わない
- processBlock内でコンソール出力を行わない
- 状態時間はサンプル数で管理する
- prepareToPlayでサンプルレート変更に対応する
- 不要なレイテンシーを追加しない
- 初期版では先読み処理を行わない

## 10. パラメータと状態保存

- AudioProcessorValueTreeStateを使用する
- DAWのプロジェクト保存と再読み込みでパラメータが復元されるようにする
- 内部の一時的なARMED、OPEN、LOCKOUT状態は、原則としてDAW保存対象にしない
- 再生開始時またはプラグイン初期化時は安全な状態から開始する
- 初期状態はARMEDとする

## 11. 実装順序

以下の順番を変更しない。

1. JUCEプロジェクト作成
2. Ableton Liveで読み込める空のVST3作成
3. パラメータのみ実装
4. DSP実装
5. UIを整える
6. 動作確認
7. リファクタリング

各段階でビルドし、前段階の動作確認が終わるまで次へ進まない。

## 12. 受け入れ条件

初期版について、最低限以下を確認する。

- Ableton LiveがVST3として認識する
- UIに指定された5つのコントロールだけが存在する
- 各パラメータの範囲と初期値が仕様通り
- SHOTの再アーム条件が仕様通り
- RETRIGのLOCKOUT終了判定が仕様通り
- ARMEDとLOCKOUTのWet出力がデジタルゼロ
- Dry/Wetが単純加算ではなくリニアクロスフェード
- 2 msフェードがOpen Timeに含まれる
- Open Timeが4 ms未満でも不正な時間計算をしない
- 0秒のOpen TimeとLockout Timeでクラッシュ、無限ループ、停止が起きない
- processBlock内でリアルタイム非安全な処理を行わない

## 13. 確定済みプロジェクト設定

### プラグイン情報

- プラグイン名: Time Gate
- 開発バージョン: 0.1.0
- メーカー／ブランド名: Spinnage
- Manufacturer Code: Spng
- Plugin Code: Tgat
- Bundle Identifier: net.spinnage.timegate

Manufacturer CodeとPlugin Codeは大文字・小文字を含めて、上記の4文字をそのまま使用する。

### JUCE

- 使用バージョン: JUCE 8.0.15
- バージョンを固定して使用する
- 管理方法: Git submodule
- 配置予定場所: external/JUCE
- submodule追加は次の開発工程で行い、今回の作業では追加しない

### 音声チャンネル構成

初期版で対応する構成は以下だけとする。

- モノラル入力 → モノラル出力
- ステレオ入力 → ステレオ出力

以下も明記する。

- 入出力のチャンネル数は一致させる
- モノラルからステレオ、またはステレオからモノラルへの自動変換は行わない
- 上記以外のチャンネル構成は受け付けない
- ステレオ時のゲート判定方法は、Threshold検出仕様が確定するまで未決事項とする

### GitHub管理方針

- GitHubリポジトリは当面Privateとする
- GitHubリモートはまだ作成しない
- commitやpushは、ユーザーの指示に従って段階的に行う

## 14. 未決事項

未決事項を、実装前にユーザー確認が必要な項目として列挙する。

- プロジェクト本体のライセンス
- 配布形態に適合するJUCEライセンス
- Threshold判定に使う入力レベルを、瞬時ピーク、平滑化ピーク、RMSなどのどれにするか
- ステレオ時のThreshold判定方法と左右リンクの仕様
- Open TimeまたはLockout Timeを動作途中に変更した場合、現在の周期へ即時反映するか、次回の状態開始時に反映するか
- 時間をサンプル数へ変換するときの正確な丸め規則
- UIウィンドウの初期サイズ

未決事項は、推測で本文の確定仕様へ昇格させないこととする。
