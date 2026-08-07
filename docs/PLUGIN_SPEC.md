# Time Gate Plugin Specification

- 文書状態: Draft 0.23
- プラグイン名: Time Gate
- 対象: Windows x64 / VST3 / Ableton Live
- 実装技術: C++ / JUCE / CMake
- この文書が実装仕様の正本であること

## 変更履歴

- Draft 0.23: UI-3第11単位「開発者用パネル基盤」を正式な次工程として追加。将来のThreshold／Time操作マッピング調整機能を載せるための内部開発専用パネルについて、`PluginEditor.cpp`の匿名namespace内に置くfile-localな`constexpr bool isDebug = false`、通常モードの既存960×540・640×360～1920×1080・16:9・現行スケール経路の完全維持、Debugモードの1500×540論理キャンバス、左960×540通常UIと右540×540 DeveloperPanel、隙間なし配置、25:9固定比、2/3～2倍の共通一様スケーリング、および1000×360～3000×1080のDebug専用サイズ範囲を確定。DeveloperPanelはEditor所有のprivate nested Componentとして新規ファイルや動的確保なしで実装し、本単位では既存Paletteのパネル色`#2E3134`による背景と通常枠色`#565B61`による1.0 logical pxの角丸なし内側枠だけを描画する。見出し、Mapping調整、Apply、Reset、Copy Settings、パネル内入力、APVTS、Automation、Plugin state、Processor、DSP、OPEN、NDR、およびTimerの変更は後工程または対象外とし、第11単位専用の受入れ条件を追加
- Draft 0.22: UI-3第10単位「OPENインジケーターの動的連動」について、実際に`GateState::open`へ入った開始だけを保持する`std::atomic<std::uint64_t>`のgeneration counterと、現在実際にOPEN中かを示す`std::atomic<bool>`をProcessorから読み取り専用getterで共有する方式を確定。Open Timeが0サンプルで直接LOCKOUTへ進む場合はcounterを増加させず点灯しない。Editor所有の単一Timerを約60 Hzで動かし、OPEN表示は毎tick確認する一方、Note Duration ReferenceはMessage Thread上の経過時間で従来どおり500 msごとに更新する。UI上の100 ms保持は`juce::Time::getMillisecondCounterHiRes()`によるEditorローカル状態だけで管理し、DSP時間へ影響させない。新規Editorは現在counterを基準値として過去イベントを無視し、生成時にDSPが現在OPENなら即時点灯して最低100 ms保持する。OPEN表示はAPVTS、DAW Automation、および状態保存の対象外とし、bounds`301, 99, 208, 208`を含む既存レイアウト、色、枠、文字なし外観を維持する。CMake構成とWindows x64 Releaseビルドは警告0・エラー0で成功し、生成した`Time Gate.vst3`を`S:\VST3\SpinnageFactory`へテスト配置した。ユーザーがAbleton Live上で通常OPEN、数msの極短OPEN、Open Time 0、Editor閉鎖中の過去イベント、現在OPEN中のEditor再生成、SHOT／RETRIG、および960×540／640×360の表示と既存UI回帰を手動確認し、すべて合格と判定したため、第10単位を正式完了とする
- Draft 0.21: UI-3第9単位「音価選択ComboBox／PopupMenuと6音価の切り替え」について、中央の音価選択をTrigger Mode ComboBoxと同じ箱型外観とし、既存`TimeGateLookAndFeel`のComboBox／PopupMenu描画を再利用すること、中央bounds`520, 464, 129, 36`と横1行レイアウトを維持すること、6音価と各換算式、初期選択`1/16`、選択直後の即時再計算、およびBPM追従用500 ms Timerの継続を確定。音価選択はEditorローカル状態だけで保持し、新規Editor生成時だけ`1/16`へ初期化し、同一Editorのhide／showでは現在選択を維持する。APVTS、DAW Automation、Plugin state、Open Time／Lockout Timeへの転送、およびテンポ同期の対象にはしない。Ableton Live受入れ中の外観調整として、Trigger Mode ComboBoxの960×540基準boundsを`305, 353, 199, 36`へ変更し、x座標と従来幅`199 logical px`を維持したままNDR音価選択ComboBoxと高さ`36 logical px`へ統一する。両ComboBoxのPopupMenu項目高は既存JUCE／LookAndFeelの標準挙動に従い、専用の抑制または固定処理を追加しない。高さ統一後のWindows x64 Release再ビルドは警告0・エラー0で成功し、VST3を`S:\VST3\SpinnageFactory`へ再配置した。ユーザーがAbleton Live上で960×540および640×360の最終外観と機能を手動確認し、第8単位で未確認だった640×360の動的NDR表示を含めて合格と判定したため、第9単位を正式完了とする。次工程はUI-3第10単位「OPENインジケーターの動的連動」とする
- Draft 0.20: UI-3第8単位「BPM取得と固定1/16 Note Duration Referenceの動的表示」について、Windows x64 Releaseビルドが最終警告0・エラー0で成功し、ユーザーがAbleton Live上で手動受入れを実施。`124.00 BPM`で`120.97 ms / 124.00 BPM`、`100.00 BPM`への変更後に`150.00 ms / 100.00 BPM`へ正常追従すること、500 ms周期を参照表示の正式な更新速度とすること、UI再表示時に最新BPMが直ちに表示され、古い124 BPM表示または静的テスト値が残らないこと、および既存NDR外観・既存コントロール・APVTS／Automation／状態保存・ゲートDSP・CMake・JUCEに回帰または変更がないことを受入れ、第8単位を正式完了。次工程をUI-3第9単位「音価選択ComboBox／PopupMenuと6音価の切り替え」とする
- Draft 0.19: UI-3第8単位を固定音価`1/16`のBPM動的連動だけに限定し、固定JUCEの`AudioProcessor::getPlayHead()`、`AudioPlayHead::getPosition()`、`PositionInfo::getBpm()`を用いた1ブロック1回のBPM取得、単一`std::atomic<double>`とquiet NaNによるAudio ThreadからMessage Threadへの共有、Editor生成直後の即時表示更新、Editor所有の500 ms Timer、停止中に`processBlock()`が呼ばれない場合の最終共有状態保持、およびBPM取得不能表示を確定。受入れ済みの横1行レイアウトと左ラベル`Note Duration Reference`を維持し、音価選択を通常のComboBox／PopupMenuとしてUI-3第9単位へ、OPENインジケーターの動的連動をUI-3第10単位へ分割。第10単位の点灯色`#FFAD56`、輝度ブーストなし、グローなし、UI上の最小点灯表示時間`100 ms`、およびDSP時間へ影響させない表示保持を確定し、残る未決事項を内部通知・時刻管理・短いOPENイベントの取りこぼし防止方式へ限定
- Draft 0.18: UI-3第7単位のNote Duration Reference静的外観とレイアウトについて、ユーザーがAbleton Live上で`960 × 540`および`640 × 360`の表示と既存コントロール操作を手動確認し、横1行のNDR表示、主要UIの上方移動、外周・区切り・背景、APVTS Attachmentおよび各操作に回帰がないことを受入れ。動的NDR機能とOPENインジケーター連動は引き続き別工程とし、UI-3第7単位を正式完了
- Draft 0.17: UI-3第7単位のNote Duration Reference横1行構成と全座標を維持し、NDR追加後の画面全体の垂直基準をそろえるため、Threshold一式、OPENインジケーター、Trigger Mode一式、およびDry/Wet一式を一律`20 logical px`上方へ移動。Draft 0.16で移動済みのOpen Time／Lockout Time縦列は追加移動せず、NDR帯、メインパネル、区切り線、および外周も変更しない。各UIグループ内部の間隔、機能、DSP、AudioProcessorValueTreeState、および動的NDR処理を変更せず、仕様書とC++を同一作業単位で更新
- Draft 0.16: UI-3第7単位のNote Duration Referenceについて、Draft 0.15で確定した横1行構成と全座標を維持し、同帯との干渉を解消するためOpen Time／Lockout Time縦列の値表示欄、ロータリーノブ、およびパラメータ名ラベルを一律`20 logical px`上方へ移動。他の既存UI座標と両列内部の間隔を変更せず、Lockout TimeラベルとNote Duration Reference帯の間に`7 logical px`の空きを確保。動的機能およびC++実装は未実施
- Draft 0.15: UI-3第7単位のNote Duration Referenceを、独立見出しと下段データ行からなる2段構成から、下部帯状領域内に左ラベル、中央の静的音価、および右の静的参照表示を並べる横1行構成へ変更。静的表示文字列、配色、フォント、文字揃え、960×540基準座標、既存2本の縦区切り線を背景で覆う処理、および将来ComboBoxへ置き換える中央領域の位置づけを確定し、指定座標に基づく既存Componentとの幾何学的な重なり記述を更新
- Draft 0.14: UI-3第7単位としてNote Duration Referenceの静的外観とレイアウトを正式に定義し、見出し、固定仮表示、配色、フォント、文字揃え、960×540基準座標、一様スケーリング、既存縦区切り線との重なり処理、および明示的な非対象を確定。UI-3では静的外観だけを実装し、BPM取得、音価からmsへの実計算、動的更新、音価選択操作、およびBPM取得不能時の切り替えは次の独立した動的実装単位へ延期するよう、既存のUI-3実装範囲を整理
- Draft 0.13: UI-3第2単位の960×540基礎面、単一メインパネル、縦区切り線、静的なOPEN消灯外観、Paletteを実装時の一次定義とする方針、UI-3第3単位の静的パラメータ名Label文字仕様、UI-3第4単位の4個のロータリーノブ静的描画仕様、UI-3第5単位の4個のSlider TextBox外観仕様、ならびにUI-3第6単位のTrigger Mode ComboBox／PopupMenu外観仕様を確定し、第3・第4単位（2026-08-06）および第5・第6単位（2026-08-07）のAbleton Live受入れ結果を記録し、UI全体の共通フォント方針、Note Duration Referenceの静的外観・参照BPM表示・テンポ取得と更新、ローカルVST3テストの標準配置先、およびリサイズ後のサイズ保持範囲を確定
- Draft 0.12: 最下段のテンポ参照エリアの名称、表示形式、読み取り専用であること、および通常のパラメータ入力UIとの視覚的な区別を確定
- Draft 0.11: UI-3のカラーパレット10色を確定し、OPENインジケーターを静的な消灯表示とするUI-3の実装範囲を明確化
- Draft 0.10: Dry/Wetの表示と直接入力を整数パーセントへ変更し、intervalを1.0 %へ変更
- Draft 0.9: UI-2の数値表示、直接入力の全文一致文法、時間の単位なし入力における5未満／5以上の単位判定、不正入力時の復元、範囲外値の処理、およびAPVTS・DAW同期要件を確定
- Draft 0.8: 通常UIのレイアウト原稿の位置づけ、960×540の基準論理サイズ、16:9固定のリサイズ範囲、均等スケーリング規則、および各Componentの基準座標を確定
- Draft 0.7: 検出エンベロープの計算式、Thresholdと再アームの判定順序、サンプル単位の状態処理順序、状態カウンター、フェードのサンプル配分と端点、およびDry/Wet平滑化を一意に確定
- Draft 0.6: ステレオ検出、検出エンベロープ、ヒステリシス、固定フェード、時間のサンプル数変換、状態途中のパラメータ変更、0秒時の有限な状態遷移、DSP初期化とホストトランスポートの仕様を確定し、JUCE submoduleの現在状態を反映
- Draft 0.5: APVTSのルート状態名、5パラメータのJUCE型・範囲・interval・正規化・表示入力変換、およびホスト状態の保存復元方式を確定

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

## 3. 想定用途と初期版の目的

Time Gateは、入力信号のアタックを指定時間の音声断片として切り出すエフェクトである。

代表的な用途は、16分音符のシンセベースなどから、各ノート冒頭の短い断片を抽出することである。

通常のインサートエフェクトとして使い、アタック後の成分を抑えることで、相対的にアタック感を強められる。

Dry/Wetを100%にすると、アタック断片だけを出力できる。

抽出したアタック断片の後段へDelay、Chorus、Reverbなどを配置できる。

元のベース本体を濁らせず、アタックを起点とした音のフラグメントや複雑なニュアンスを追加する用途を想定する。

SHOTと長いLockout Timeを組み合わせ、一定区間内の最初のアタックだけを抽出する用途を想定する。

全音符に近いLockout Timeを設定し、小節頭付近で最初に鳴るベース音だけをWet側へ通す利用例がある。

以下も明記する。

- Time Gate自体は、アタックを入力信号より大きく増幅するエフェクトではない
- アタック後の成分を抑えることで、アタックを相対的に目立たせる
- 標準的なコンプレッサーとは異なり、入力がThreshold以上のままでもOpen Time終了時には必ず閉じる
- 標準的なノイズゲートとは異なり、入力がThreshold以上である間ずっと開き続けるのではなく、固定されたOpen Timeで閉じる
- 初期版は、実際のSpinnageの楽曲とシンセベースへ適用し、音楽的な効果を体感・評価するための実用試作版とする
- ホストの小節頭へ強制同期する機能は初期版へ追加しない
- 長いLockout Timeによる抽出周期は、ホスト小節頭ではなく最初のトリガーを起点とする
- 機能拡張は、初期版を実際の楽曲で使用した後に判断する

## 4. Threshold検出方式

初期版のThreshold検出方式は以下のとおりとする。

- 入力音声の生のサンプル値を、そのままThreshold判定に使用しない
- 入力絶対値に対するサンプル単位のピーク・エンベロープフォロワーを使用する
- モノラルでは、そのサンプルの絶対値を検出入力とする
- ステレオでは、同じサンプル位置における左右チャンネルの絶対値のうち、大きい方を検出入力とする
- 左右で別々の状態機械を持たず、1つの共有検出エンベロープと1つの共有ゲート状態を使用する
- ゲート用エンベロープは両チャンネルへ同じ値を適用する
- 検出エンベロープのAttack Timeは内部固定値0.10 msとする
- 検出エンベロープのRelease Timeは内部固定値30.00 msとする
- `attackTimeSeconds`は0.00010、`releaseTimeSeconds`は0.03000とする
- Attack TimeとRelease Timeは、1次IIRフィルターが最終値へ約63.2%到達する時定数として定義する
- AttackとReleaseの係数は、`prepareToPlay()`で渡されたsample rateから自然指数関数を使用して計算する
- AttackとReleaseはユーザー向けパラメータにしない
- 検出入力と検出エンベロープはリニアゲイン値で扱い、dB値のままエンベロープ処理しない
- 低音波形の各周期やゼロクロスを、別々のアタックとして誤検出しない設計とする
- Threshold付近の微小な揺れによる連続トリガーを防ぐため、内部固定値3.00 dBのヒステリシスを使用する
- ヒステリシス幅はユーザー向けパラメータにしない
- 検出用エンベロープと、Wet信号に適用するゲート用フェードは、別の処理として実装する
- 検出処理に先読みを使用しない
- 検出処理による追加レイテンシーを報告しない

### 検出エンベロープの計算式

検出入力を`x`、直前の検出エンベロープを`ePrev`、現在の検出エンベロープを`e`とする。

```text
attackCoefficient =
    exp(-1 / (attackTimeSeconds × sampleRate))

releaseCoefficient =
    exp(-1 / (releaseTimeSeconds × sampleRate))
```

各サンプルで次の式により更新する。

```text
x > ePrevの場合:
e = attackCoefficient × ePrev
    + (1 - attackCoefficient) × x

それ以外:
e = releaseCoefficient × ePrev
    + (1 - releaseCoefficient) × x
```

### Thresholdと再アームThreshold

ユーザー設定Thresholdを`thresholdDb`とし、判定に使用するリニアゲイン値を次のように求める。

```text
triggerThreshold =
    decibelsToGain(thresholdDb)

rearmThreshold =
    decibelsToGain(thresholdDb - 3.00)
```

検出エンベロープを更新した後、各サンプルで次の順序により判定する。

1. `isTriggerArmed`が`false`で、検出エンベロープが`rearmThreshold`以下なら`true`へ戻す。
2. `isTriggerArmed`が`true`で、検出エンベロープが`triggerThreshold`以上なら、そのサンプルでトリガーイベントを1回発生させ、直ちに`false`へする。

- 1サンプルで発生できるトリガーイベントは最大1回とする
- 初期状態では`isTriggerArmed`は`true`とする
- リセット後、最初の入力サンプルで検出エンベロープがThreshold以上に達した場合はトリガー可能とする
- OPEN中、または残りサンプル数が1以上のLOCKOUT中に発生したトリガーイベントは保存・予約せず、そのサンプルで消費して無視する
- 残りサンプル数0を前のサンプルから持ち越したLOCKOUT終了判定サンプルでは、同じサンプルで新しく発生したトリガーイベントを第7節のLOCKOUT終了規則に従って扱う。このイベントも次のサンプルへ保存・予約しない
- 再アーム処理自体はARMED、OPEN、LOCKOUTのすべてで継続する
- Threshold変更は現在の`triggerThreshold`と`rearmThreshold`へ直ちに反映する
- Thresholdを下げたことで、ARMED中の検出エンベロープが新しい`triggerThreshold`以上になった場合もトリガー条件を満たす

## 5. UI仕様

初期版のUIには、以下の5つのプラグインパラメータを操作するコントロールを配置する。

- Threshold
- Open Time
- Lockout Time
- Dry/Wet
- Trigger Mode

Threshold、Open Time、Lockout Time、Dry/Wetはロータリーノブとする。

Trigger Modeはプルダウン方式とし、以下の2つを選択できる。

- SHOT
- RETRIG

Trigger ModeはAudioProcessorValueTreeStateへ接続し、DAWプロジェクト保存と再読み込みで復元する。

- ホストへ公開するプラグインパラメータは、Threshold、Open Time、Lockout Time、Dry/Wet、Trigger Modeの5つだけである。
- 通常UIには、上記5つのプラグインパラメータを操作するコントロールのみを配置する。
- ゲート状態インジケーター、音価参照表示、IsDebug時の開発者用パネルは非パラメータ要素として許可する。

## 6. パラメータ仕様

以下を正式なパラメータ定義とする。

| 表示名 | パラメータID | JUCE型 | 範囲 | 初期値 | interval | 正規化マッピング |
| --- | --- | --- | --- | --- | --- | --- |
| Threshold | threshold | `juce::AudioParameterFloat` | -60.00～0.00 dB | -18.00 dB | 0.01 | 正規化値0.5 = -10.00 dB |
| Open Time | openTime | `juce::AudioParameterFloat` | 0.0～4.0秒 | 0.5秒 | 0.0001秒 | 正規化値0.5 = 0.50秒 |
| Lockout Time | lockoutTime | `juce::AudioParameterFloat` | 0.0～4.0秒 | 0.5秒 | 0.0001秒 | Open Timeと同一 |
| Dry/Wet | dryWet | `juce::AudioParameterFloat` | 0～100% | 100% | 1.0 % | リニア |
| Trigger Mode | triggerMode | `juce::AudioParameterChoice` | SHOT / RETRIG | SHOT | 該当なし | SHOT = 0、RETRIG = 1 |

上表の`threshold`、`openTime`、`lockoutTime`、`dryWet`、`triggerMode`を正式なパラメータIDとする。

- 表示名はユーザーへ表示する名称、パラメータIDは内部でパラメータを一意に識別する文字列であり、両者を混同しない
- 一度公開したパラメータIDは、ホストオートメーションおよび既存のDAWプロジェクトとの互換性に影響するため、不用意に変更しない
- 5パラメータすべての`juce::ParameterID`のversion hintは`1`とする
- パラメータIDの文字列は上表の確定値から変更しない

### 数値表示と直接入力の共通仕様

Threshold、Open Time、Lockout Time、Dry/Wetの4つのSliderでは、Slider内のTextBoxを編集可能にする。

Threshold、Open Time、Lockout Timeの表示文字列は小数点以下2桁へ通常の数値丸めを行う。Dry/Wetの表示文字列は小数点以下を表示せず、整数とする。表示形式は表示だけに適用し、表示のためにAudioProcessorValueTreeStateの保存値を変更しない。入力された値は、第6節で定める各パラメータの`NormalisableRange`によるintervalへのスナップと範囲制限を受けた後に保存・表示する。パラメータ固有の範囲処理を変更または重複実装しない。

TextBoxの編集終了時は以下のとおりとする。

- Returnキーでは入力を確定する
- フォーカス喪失では入力を確定する
- Escapeキーでは編集内容を取り消し、編集開始前の有効な表示へ戻す

入力文字列は前後の空白を除去した後、文字列全体が許可された文法と一致する場合だけ正常入力とする。前後の空白は許可するが、数値途中の空白は許可しない。数値と単位の間には空白があってもなくてもよい。

許可する数値形式は以下とする。

- 整数または小数
- 先頭の`+`または`-`は省略可能
- 小数点にはASCIIのピリオド`.`を使用する
- 小数点を使用する場合は、小数点の前後に数字を必要とする

パラメータ固有の入力仕様は、この共通数値文法に優先する。Dry/Wetでは、共通数値文法で許可される小数であっても拒否し、整数だけを許可する。

正常な数値部分の例:

```text
0
-17
+3
0.25
-17.35
250.00
```

以下は許可しない。

- `.5`または`1.`のように小数点の片側に数字がない表記
- 指数表記
- 桁区切り
- カンマ小数点
- 数値途中の空白
- 数値の前後にある未定義文字
- 不明な単位
- 単位の後ろにある追加文字

不正な数値部分または文字列の例:

```text

.5
1.
+
-
1.2.3
--12
++12
+-12
1e3
1E3
1,000
1,25
1 000
abc
12abc
12 ms extra
NaN
nan
INF
inf
Infinity
-infinity
%
dB
ms
s
```

空文字列、NaN、正負の無限大、およびその他の非有限値は、大文字小文字にかかわらず不正入力として拒否する。

不正入力時は以下のすべてを満たす。

- Slider値を変更しない
- AudioProcessorValueTreeStateの値を変更しない
- DAWホストへ値変更を通知しない
- 不要なparameter gestureを開始しない
- 不正な値を0へ変換しない
- 現在の有効なSlider値を正しい表示形式で再表示する
- Threshold、Open Time、Lockout Time、Dry/Wetのすべてで同じ動作とする

復元には別途保存した古い値のキャッシュを使用せず、DAWオートメーションやLive Set復元を反映した現在の有効なSlider値を使用する。不正なTextBox入力は、SliderAttachmentおよびAudioProcessorValueTreeStateの値変更経路へ到達する前に拒否する。

文法的に不正な入力と、文法的には正常だが範囲外の入力を区別する。文法的に不正な入力では値を変更しない。範囲外の正常な入力は、既存の`NormalisableRange`とAudioProcessorValueTreeStateの範囲内へ制限して反映する。範囲制限およびintervalへのスナップのために、既存のパラメータ範囲処理を変更または重複実装しない。

直接入力の実装後も以下を維持する。

- Slider操作からAudioProcessorValueTreeStateへの同期
- 正常なTextBox入力からAudioProcessorValueTreeStateへの同期
- AudioProcessorValueTreeStateからSlider表示への同期
- Ableton Live側のパラメータ変更からUIへの同期
- オートメーション再生中の表示更新
- Live Set保存・復元
- プラグインUIを閉じて再度開いた場合の表示復元
- 第6節で定めるparameter ID、範囲、初期値、interval、skew、正規化マッピング

### Dry/Wetパラメータ

- 表示名は`Dry/Wet`とする
- パラメータIDは`dryWet`とする
- JUCE型は`juce::AudioParameterFloat`とする
- 最小値は0、最大値は100、初期値は100、intervalは1.0 %とする
- パラメータの正規化マッピングはリニアとする
- 表示は小数点以下を表示せず、整数と`%`の間に半角スペースを入れる。表示例は`0 %`、`25 %`、`50 %`、`100 %`とする
- 直接入力では整数だけを受け付け、先頭の`+`または`-`を許可する
- `%`は省略可能とし、数値と`%`の間の空白も省略可能とする。前後の空白は第6節の共通仕様に従って許可する
- 単位なし入力はパーセント値として解釈する
- Dry/Wetのパラメータ固有仕様は共通数値文法に優先し、共通数値文法で許可される小数であっても拒否する
- `0`、`50`、`+25`、`-1`、`100`、`50%`、`50 %`を文法的に正常な入力とする
- `50.0`、`50.00`、`50.5 %`、`.5`、`1.`、`1e2`、`50 percent`、`50 % extra`、`abc`、`NaN`、`Infinity`、`%`を不正入力として拒否する
- 文法的に正常だが範囲外の整数は、既存の`NormalisableRange`によって0～100の範囲内へ制限する。`-1`は`0 %`、`150`は`100 %`とする
- 文法的に不正な入力と範囲外の正常入力を区別する。不正入力では第6節の共通仕様に従い、Slider値とAudioProcessorValueTreeStateの値を変更せず、DAWホストへ通知せず、不要なparameter gestureを開始せず、現在の有効値を整数パーセント形式で再表示する
- Slider操作、正常なTextBox直接入力、Ableton Live側のパラメータ操作、オートメーション、Live Set保存・復元、およびUIを閉じて再表示した場合は、1 %刻みの整数パーセント値として同期を維持する
- パラメータ正規化のリニア性と、将来の音声クロスフェード方式は別の仕様として扱う

## 7. 状態仕様

### ARMED

- トリガーを待つ状態。
- 第4節の判定によるトリガーイベントが発生した場合、OPEN開始処理を行う。

### OPEN

- Wet信号を出力する状態。
- Open Timeが終了したらLOCKOUTへ移行する。
- OPEN中に発生したトリガーイベントはそのサンプルで消費して無視し、OPEN時間を延長または再開始しない。

### LOCKOUT

- Wet信号を強制的にデジタルゼロにする状態。
- 残りサンプル数が1以上のLockout Time中に発生したトリガーイベントはそのサンプルで消費して無視し、保存または予約しない。
- 残りサンプル数0を前のサンプルから持ち越した終了判定サンプルだけは、同じサンプルの新しいトリガーイベントを以下のLOCKOUT終了規則に従って扱う。

### 0秒時の有限な状態遷移

- Open Timeが0サンプルの場合、そのトリガーではWet信号を1サンプルも出力せずLOCKOUTへ進む
- Lockout Timeが0サンプルの場合でも、LOCKOUT終了判定を再帰的に同一サンプル内で繰り返さない
- 0サンプルのLOCKOUT終了判定は、次のサンプル処理機会に1回だけ行う
- RETRIG、Open Time 0秒、Lockout Time 0秒、入力がThreshold以上という組み合わせでも、1サンプル内で無限に状態遷移しない
- 1サンプル内に新しいOPEN周期を開始できる回数は最大1回とする
- 上記の場合もクラッシュ、停止、負のカウンター、無限ループを発生させない

### OPEN開始時の処理

ARMEDでトリガーイベントを受けた場合は、次の順序で処理する。

- Open Timeの現在値をサンプル数へ変換し、そのOPEN周期用にラッチする
- Open Timeが1サンプル以上なら直ちにOPENへ移行し、トリガーを検出した現在のサンプルをOPENの1サンプル目とする
- Open Timeが0サンプルならOPENのWet信号を1サンプルも出力せず、直ちにLOCKOUTへ移行してLockout Timeの現在値をラッチする
- Open Timeが0サンプルでLockout Timeが1サンプル以上の場合、トリガーを検出した現在のサンプルをLOCKOUTの1サンプル目として数える
- Open TimeとLockout Timeが両方0サンプルの場合、LOCKOUT終了判定は次のサンプルまで行わない

### LOCKOUT終了時の処理

LOCKOUT状態かつ残りサンプル数0が前のサンプルから持ち越された場合、そのサンプルで終了判定を1回だけ行う。

SHOTの場合:

- ゲート状態をARMEDへ戻す
- 検出エンベロープが`triggerThreshold`以上であることだけを理由にOPENしない
- 同じサンプルで新しく発生した有効なトリガーイベントがある場合だけ、通常のARMED動作としてOPENできる
- `isTriggerArmed`は検出処理によって管理し、LOCKOUT終了時に強制的に`true`へしない

RETRIGの場合:

- LOCKOUT終了判定時の現在の検出エンベロープが`triggerThreshold`以上なら、`isTriggerArmed`に関係なくOPENを開始する
- 検出エンベロープが`triggerThreshold`未満ならARMEDへ戻る
- RETRIGによるOPEN開始も、同じサンプル内では最大1回とする
- RETRIGによるOPEN開始時もOpen Timeの現在値をラッチする
- Open Timeが0サンプルの場合も、同一サンプル内で再帰的なLOCKOUT終了判定を行わない
- RETRIGのLOCKOUT終了判定でOPENを開始した場合、同じサンプルのトリガーイベントによって2回目のOPENを開始しない

## 8. Thresholdパラメータ

- 表示名: `Threshold`
- パラメータID: `threshold`
- JUCE型: `juce::AudioParameterFloat`
- 範囲: -60.00～0.00 dB
- 初期値: -18.00 dB
- interval: 0.01
- `juce::NormalisableRange<float>`を使用する
- 正規化値0.5が-10.00 dBに対応するよう、`setSkewForCentre(-10.0f)`相当のマッピングを使用する
- 表示は常に小数点以下2桁とする
- 表示例: -17.35 dB
- 数値とdBの間には半角スペースを入れる
- dBの表記は必ず大文字のdBとする
- 通常UIからの直接入力に対応する
- ノブ付近の値表示を編集可能にする
- `-17.35`のような数値だけの入力を受け付ける
- `-17.35 dB`のような単位付き入力も受け付け、`dB`の大文字小文字を区別しない
- 数値と`dB`の間の空白は入力時には省略可能とし、`-17.35dB`、`-17.35db`、`-17.35 DB`も正常入力とする
- 単位なし入力はdB値として解釈する
- 直接入力の精度は0.01 dBとする
- 入力した値を小数点以下1桁へ丸めない
- 文法的に正常だが範囲外の値は-60.00～0.00 dBへ制限する。`-100`は`-60.00 dB`、`3`は`0.00 dB`とする
- 不正入力では第6節の共通仕様に従い、現在の有効なSlider値を再表示する
- 内部値は十分な精度の浮動小数点で保持する
- DAWオートメーション対象とし、実値はintervalの0.01 dB刻みへ制限する
- 0.00 dBと-60.00 dBへ正確に到達できること
- 直接数値入力は正規化マッピングに影響されない

## 9. Open TimeとLockout Time

### Open Time

- 表示名: `Open Time`
- パラメータID: `openTime`
- JUCE型: `juce::AudioParameterFloat`
- 内部単位: 秒
- 最小値: 0.0
- 最大値: 4.0
- 初期値: 0.5
- interval: 0.0001秒
- `juce::NormalisableRange<float>`を使用する
- 正規化値0.5が0.50秒に対応するよう、`setSkewForCentre(0.5f)`相当のマッピングを使用する
- 0秒と4秒の両端へ正確に到達できること

### Lockout Time

- 表示名: `Lockout Time`
- パラメータID: `lockoutTime`
- JUCE型: `juce::AudioParameterFloat`
- 内部単位、範囲、初期値、interval、非線形マッピング、表示変換、入力変換はOpen Timeと同一とする

通常UIからの直接入力に対応する。

- Open Timeの値表示を編集可能にする
- Lockout Timeの値表示を編集可能にする
- msまたはsの単位を伴う時間値を入力できるようにし、単位の大文字小文字を区別しない
- 数値と単位の間の空白は入力時には省略可能とする
- 単位付き入力では明記された単位を常に優先する
- `250 ms`、`250MS`、`0.25 s`、`1.25 s`、`4000 ms`を正常入力とする
- 文法的に正常だが範囲外の単位付き入力は、単位を秒へ変換した後で0～4秒へ制限する
- `5000 ms`と`5 s`は`4.00 s`、`-100 ms`と`-1 s`は`0.00 ms`とする
- 単位付き入力には、単位なし入力の5未満／5以上による自動判定を適用しない
- `4.10 ms`は`4.10 ms`、`4.10 s`は`4.00 s`、`250 ms`は`250.00 ms`、`250 s`は`4.00 s`とする
- 不正入力では第6節の共通仕様に従い、現在の有効なSlider値を再表示する

単位なし入力は数値によって秒またはミリ秒を自動判定する。

- 解析後の数値が5未満の場合は秒として扱う。整数、小数、正の値、0、負の値のすべてに適用する
- 解析後の数値が5以上の場合はミリ秒として扱う
- 自動判定は入力文字列に小数点が含まれるかどうかではなく、解析後の数値そのものによって行う
- `0`は`0.00 ms`、`0.25`は`250.00 ms`、`1`は`1.00 s`、`1.25`は`1.25 s`、`4`と`4.00`は`4.00 s`とする
- `4.01`、`4.10`、`4.99`は秒として解釈した後、最大値の`4.00 s`へ制限する
- `5`と`5.00`は`5.00 ms`とする
- `250`と`250.00`はともに`250.00 ms`とする
- `1000`は`1.00 s`、`2500`は`2.50 s`、`4000`は`4.00 s`とする
- 4000を超える単位なしの正常な数値はミリ秒として解釈した後、最大4秒へ制限する。`4001`と`5000`は`4.00 s`とする
- 負の単位なし数値は5未満であるため秒として解釈した後、最小値の0秒へ制限する。`-1`と`-250`は`0.00 ms`とする

Open TimeとLockout Timeのintervalは0.0001秒、すなわち0.10 msのまま変更しない。単位を解釈して秒へ変換した後、既存の`NormalisableRange`による0～4秒の範囲制限とintervalへのスナップを適用する。

- 明示的なミリ秒入力`4.01 ms`は4.01 msと解釈した後、0.10 ms刻みへスナップして`4.00 ms`とする
- 明示的なミリ秒入力`4.10 ms`は`4.10 ms`へ正確に到達する

表示仕様は以下とする。

- 1秒未満は内部の秒値をミリ秒へ変換して表示する
- ミリ秒表示は小数点以下2桁とする
- 1秒以上は秒表示とする
- 秒表示は小数点以下2桁とする
- msとsの切り替えは、表示用に丸める前の実際の保存値で判定する
- 数値と単位の間に半角スペースを入れる

表示例:

- 20.00 ms
- 250.00 ms
- 999.90 ms
- 1.00 s
- 1.25 s
- 4.00 s

## 10. フェード仕様

- Fade InとFade Outは、それぞれ内部固定値2.00 msとする
- 2.00 msは初期候補ではなく、確定仕様とする
- フェードカーブはリニアとする
- Fade InとFade OutはOpen Time全体に含める
- Fade InとFade Outを重複させない
- Open Timeが0サンプルの場合、Wet信号を出力しない
- Fade InとFade Outはユーザー向けパラメータにしない

固定フェードサンプル数は次の式で求める。

```text
fixedFadeSamples =
    llround(0.002 × sampleRate)
```

OPENの総サンプル数を`N`とする。`N`が`2 × fixedFadeSamples`以上の場合:

```text
fadeInSamples  = fixedFadeSamples
fadeOutSamples = fixedFadeSamples
```

`N`が`2 × fixedFadeSamples`未満の場合は整数除算を使用して次のように求める。

```text
fadeInSamples  = (N + 1) / 2
fadeOutSamples = N - fadeInSamples
```

- `fadeInSamples`と`fadeOutSamples`は重複させない
- 両者の合計は`N`以下とする
- 短いOPENが奇数サンプルの場合、Fade In側へ1サンプル多く割り当てる
- `N`が0の場合は両方0とする
- 固定2.00 msの丸め後が0サンプルとなる異常に低いsample rateでも、負数、除算エラー、無限ループを起こさない

### ゲート用エンベロープの値

OPEN周期内の0始まりのサンプル位置を`openSampleIndex`とする。

Fade In区間では次の値を使用する。

- `fadeInSamples == 1`の場合、`gateGain`は1.0とする
- `fadeInSamples > 1`の場合、次の式を使用する

```text
gateGain =
    openSampleIndex / (fadeInSamples - 1)
```

これによりFade Inの最初は0.0、最後は1.0となる。

Fade Out区間の0始まり位置を`fadeOutIndex`とする。

```text
fadeOutStartIndex = N - fadeOutSamples
fadeOutIndex = openSampleIndex - fadeOutStartIndex
```

`openSampleIndex`が0以上`fadeInSamples`未満ならFade In区間、`fadeOutStartIndex`以上`N`未満ならFade Out区間とする。両区間は重複しない。

- `fadeOutSamples == 1`の場合、`gateGain`は0.0とする
- `fadeOutSamples > 1`の場合、次の式を使用する

```text
gateGain =
    1.0 - fadeOutIndex / (fadeOutSamples - 1)
```

これによりFade Outの最初は1.0、最後は0.0となる。Fade InとFade Out以外のOPEN区間では`gateGain`を1.0とする。

- ARMEDおよびLOCKOUTでは`gateGain`へ正確な0.0を代入し、非常に小さい残留値を保持しない
- Open Timeが1サンプルの場合、その1サンプルのゲインは1.0とする
- Open Timeが2サンプルの場合、最初のサンプルは1.0、最後のサンプルは0.0とする
- OPEN終了後の最初のLOCKOUTサンプルは0.0とする
- ゲート用エンベロープは前のOPEN周期の値を次の状態へ持ち越さない

## 11. Trigger Mode

Trigger ModeのUI形式をプルダウン方式とする。

- 表示名は`Trigger Mode`とする
- パラメータIDは`triggerMode`とする
- JUCE型は`juce::AudioParameterChoice`とする
- 選択肢は次の順番とする
  1. `SHOT`
  2. `RETRIG`
- 初期値はSHOT
- 内部インデックスはSHOTを0、RETRIGを1とする
- 表示文字列は選択肢名をそのまま使用する
- 現在の選択値をプルダウン内に表示する
- AudioProcessorValueTreeStateへ接続する
- DAWプロジェクト保存と再読み込みで復元する
- DAWオートメーション対象とする

SHOTとRETRIGの既存の状態遷移仕様は変更しない。

### SHOT

- 第4節の判定によるトリガーイベントでOPENを開始する
- OPEN終了後はLOCKOUTへ移行する
- LOCKOUT終了時に検出エンベロープが`triggerThreshold`以上であることだけを理由に再トリガーしない
- `isTriggerArmed`はLOCKOUT終了時に強制変更せず、検出処理による再アームと新しいトリガーイベントに従う

### RETRIG

- ARMED中は第4節の判定によるトリガーイベントでOPENを開始する
- OPEN終了後はLOCKOUTへ移行する
- LOCKOUT終了時点で検出エンベロープが`triggerThreshold`以上なら、`isTriggerArmed`に関係なく即座に次のOPENを開始する
- LOCKOUT終了時点で検出エンベロープが`triggerThreshold`未満なら、ARMEDへ戻る

LOCKOUT終了時の遷移判定には、その時点におけるTrigger Modeの現在値を使用する。

## 12. 音声仕様

- OPEN中のみWet信号を出力する
- ARMED中のWet信号は完全なデジタルゼロ
- LOCKOUT中のWet信号は完全なデジタルゼロ
- Dry信号は常に入力信号をそのまま使用する
- DryとWetを単純加算しない
- Wet信号は入力信号にゲート用エンベロープを乗算したものとする
- 初期版では追加ゲインや自動メイクアップゲインを持たない

Dry/Wet値を0.0～1.0のmとした場合、出力は概念上以下とする。

Output = Dry × (1.0 - m) + Wet × m

- Dry/Wetが0%なら、状態にかかわらずDry入力を出力する
- Dry/Wetが100%でARMEDまたはLOCKOUTなら、出力はデジタルゼロになる
- Dry/WetにはJUCEのリニアな値平滑化、またはそれと同等のサンプル単位リニアランプを使用する
- Dry/Wetの5.00 ms平滑化時間は内部固定値で、ユーザー向けパラメータにしない
- Dry/Wetの0.00～100.00%を0.0～1.0へ変換して使用する
- `prepareToPlay()`では、その時点のDry/Wetパラメータ値を平滑化値の現在値と目標値の両方へ設定し、0から設定値までの不要なフェードを行わない
- Dry/Wetが変更された場合、現在の平滑化値から新しい目標値まで5.00 msで直線的に移動する
- ランプ途中で再度変更された場合、その時点の現在値から新しい目標値へ向けて新しい5.00 msランプを開始する

各サンプルのDry/Wet平滑化値を`m`として、次の式を使用する。

```text
Output =
    Dry × (1 - m)
    + Wet × m
```

- Wetは入力サンプル×ゲート用エンベロープとする
- Dryは処理前の同じ入力サンプルとする
- すべてのチャンネルへ同じ`m`と同じゲート用エンベロープを適用する

## 13. リアルタイム処理

- DSPはリアルタイムセーフにする
- processBlock内で動的メモリ確保を行わない
- processBlock内でファイルアクセスを行わない
- processBlock内でロックや待機を行わない
- processBlock内でコンソール出力を行わない
- 状態時間はサンプル数で管理する
- Open Time、Lockout Time、固定フェード時間は、秒数×sample rateを最も近い整数サンプルへ丸める
- 実装では`std::llround`相当の丸めを使用する
- 変換結果は0以上の整数へ制限する
- Open TimeはOPENへ入る時点の値をサンプル数へ変換して固定し、そのOPENが終了するまで変更しない
- OPEN途中でのOpen Time変更は、次にOPENへ入るときから反映する
- Lockout TimeはLOCKOUTへ入る時点の値をサンプル数へ変換して固定し、そのLOCKOUTが終了するまで変更しない
- LOCKOUT途中でのLockout Time変更は、次にLOCKOUTへ入るときから反映する
- Thresholdは現在値を検出処理へ反映し、専用の平滑化は行わない
- `prepareToPlay()`では、検出エンベロープ、ゲート用エンベロープ、状態カウンター、再アーム状態を初期化し、ARMEDへ戻す
- sample rateが変更された場合も、`prepareToPlay()`によって同じ安全な初期化を行う
- `releaseResources()`でも一時的なDSP状態を安全な初期値へ戻す
- プラグインはホストの再生位置、小節位置、再生開始、停止、シーク、ループジャンプを状態機械の条件に使用しない
- ホストの停止、再開、シーク、ループジャンプだけを理由とした明示的な状態リセットは行わない
- ホストが`prepareToPlay()`を再度呼んだ場合は、その時点で安全な初期化を行う
- 不要なレイテンシーを追加しない
- 初期版では先読み処理を行わない
- 音声スレッドからUIを直接更新しない
- BPM取得、インジケーター、開発者用パネルのデータは、音声スレッドからUIへ直接渡さない
- BPM値や状態情報は、ロック不要な方法でUIへ渡す
- IsDebug = 0の場合、通常ユーザー画面には開発者用パネルを表示しない

### 1サンプル内の処理順序

各サンプルを必ず次の順序で処理する。

1. そのサンプルで必要な現在のパラメータ値を読み取る。
2. モノラルまたはステレオの検出入力を計算する。
3. 検出エンベロープを更新する。
4. ヒステリシスの再アーム判定とトリガー判定を行う。
5. 前のサンプルからLOCKOUT状態かつ残りサンプル数0で持ち越された場合、LOCKOUT終了判定を1回だけ行う。
6. ARMED状態でそのサンプルのトリガーイベントがある場合、OPENを開始する。
7. そのサンプルのゲート用エンベロープ値を計算する。
8. Dry/Wetクロスフェードを適用して出力する。
9. そのサンプルに対応する状態残りサンプル数を、0未満にならないよう1だけ減らす。
10. OPENの残りサンプル数がこの減算によって0になった場合、次のサンプルに備えてLOCKOUTへ移行し、Lockout Timeの現在値をラッチする。
11. LOCKOUTの残りサンプル数がこの減算によって0になった場合も、そのサンプル内では終了判定を行わず、LOCKOUT状態のまま次のサンプルへ持ち越す。

- 同じサンプル内で状態終了判定を再帰的に繰り返さない
- 同じサンプル内で新しいOPENを開始できる回数は最大1回とする
- OPEN開始の判定に使用したサンプルを、OPENの最初のサンプルとして扱う
- 先読みや入力遅延を追加しない

### 状態カウンターの定義

- `remainingStateSamples`は、現在のサンプルを含め、その状態でこれから処理するサンプル数を表す
- OPENへ`N`サンプルで入った場合、OPENの最初のサンプルを出力した後に`N`から1減らす
- 残り1のOPENサンプルを処理した後に0となり、次のサンプルに備えてLOCKOUTへ移行する
- LOCKOUTへ`M`サンプルで入った場合も、LOCKOUTの各サンプルを処理した後に1減らす
- LOCKOUTの残りが0になったサンプルでは終了判定を行わず、次のサンプルの処理開始時に1回だけ終了判定する
- カウンターを負数にせず、0から減算しない

## 14. パラメータと状態保存

- パラメータ管理には`juce::AudioProcessorValueTreeState`を使用する
- APVTSのルート状態名は`TimeGateParameters`とする
- ホストへ公開する5つのプラグインパラメータをAPVTSで管理する
- `getStateInformation()`ではAPVTSの`copyState()`から`ValueTree`を取得し、XMLへ変換して出力バイナリへ保存する
- `setStateInformation()`では入力バイナリからXMLを復元する
- 復元したXMLが有効で、ルート要素がAPVTSのルート状態名`TimeGateParameters`と一致する場合だけAPVTSの`replaceState()`で状態を置き換える
- 不正なデータ、またはルート名が異なるデータではAPVTSの状態を変更しない
- DAWのプロジェクト保存と再読み込みで5つの公開パラメータを復元する
- ARMED、OPEN、LOCKOUT、状態カウンター、検出エンベロープ、ゲート用エンベロープ、再アーム状態などの一時的DSP状態は保存・復元しない
- プラグイン生成時の安全な初期状態はARMEDとする
- 音価参照表示、IsDebug、開発者用調整値は保存対象にしない
- このホスト状態保存と復元はパラメータ基盤の実装範囲に含める
- ホスト状態保存はユーザーが名前を付けて管理するプリセット機能とは別の機能とする
- ユーザー向けプリセット機能は今回実装しない

## 15. 実装順序

以下の順番を変更しない。

1. JUCEプロジェクト作成
2. Ableton Liveで読み込める空のVST3作成
3. パラメータのみ実装
4. DSP実装
5. UIを整える
6. 動作確認
7. リファクタリング

- 各段階でビルドし、前段階の動作確認が完了するまで次へ進まない。

UI-3第7単位以降は、次の順序で分割して実装する。

1. UI-3第7単位: Note Duration Referenceの静的外観とレイアウト（完了済み）
2. UI-3第8単位: 固定音価`1/16`のBPM取得、ms換算、および動的表示（完了済み）
3. UI-3第9単位: 音価選択ComboBox／PopupMenuと6音価の切り替え（完了済み）
4. UI-3第10単位: OPENインジケーターのDSP連動とUI上の最小`100 ms`点灯保持（完了済み）
5. UI-3第11単位: 開発者用パネル基盤（完了済み）

## 16. 通常UIの構成とレイアウト

初期版のプラグインパラメータは以下の5つだけとする。

- Threshold
- Open Time
- Lockout Time
- Dry/Wet
- Trigger Mode

通常UIには、この5パラメータを操作するコントロールを配置する。

追加で、以下の非パラメータ要素を配置できる。

- ゲート状態インジケーター
- Note Duration Referenceパネル
  - UI-3第7単位では、横1行の静的な左ラベル、静的音価、および静的なms／BPM参照表示
  - UI-3第8単位では、横1行の現行外観と固定音価`1/16`を維持したまま、ホストBPMに基づく換算時間と参照BPMを動的表示
  - UI-3第9単位では、固定音価表示を通常の音価選択ComboBoxへ置き換え、選択音価の換算時間を表示

### レイアウト原稿の位置づけ

ユーザーが作成した1280×720のレイアウト原稿を、通常UIの配置に関する正本とする。ただし、原稿はレイアウトを示す設計原稿であり、UI実装へ画像として使用しない。

- PNGなどの画像をUI実装へ使用せず、背景画像としても読み込まない
- JUCEのComponent、ベクター描画、LookAndFeelで再現する
- 原稿の白背景、線色、フォントは最終デザイン指定ではない
- 原稿から確定するのは、各要素の位置関係、並び、相対的な大きさである
- 最終配色は第19節どおり、灰色基調にオレンジの強調色を使用し、OPENインジケーターの点灯色は`#FFAD56`とする
- 原稿に存在しないプラグイン名、ロゴ、追加ボタン、追加ラベルを通常UIへ追加しない

### 通常UIのサイズとリサイズ

- 基準論理サイズ、および新規Time Gateインスタンスの初回表示サイズは960×540とする
- ユーザーによる拡大・縮小を有効にし、アスペクト比を16:9で固定する
- 最小サイズは640×360、最大サイズは1920×1080とする
- 横方向または縦方向だけを独立して引き伸ばす変形は許可しない
- 400×200は旧仮エディターのサイズであり、本UIの仕様ではない
- 同一のAbleton Live起動中は、同じTime Gateインスタンスについて最後に使用したサイズを保持する
- 同じTime Gateインスタンスのプラグイン画面を閉じて再度開いた場合は、最後に使用したサイズを復元する
- Ableton Liveを完全終了して再起動した場合は、960×540へ戻す
- サイズはLive Set、AudioProcessorValueTreeState、およびプラグイン状態保存データへ含めない
- Time Gateインスタンスを削除して新しく挿入した場合も、960×540から開始する
- 最後に使用したサイズは、現在のTime Gateインスタンスが生きている間だけの一時的なUI状態として扱う

### スケーリング規則

`isDebug == false`の通常モードでは960×540を基準座標系とする。現在幅を`W`、現在高さを`H`とし、16:9を維持するため、共通スケール値を次の等価な式で求める。

```text
scale = W / 960
scale = H / 540
```

各Componentのx位置、y位置、幅、高さへ同じ`scale`を掛ける。フォントサイズ、線幅、角丸半径、ノブ描画、数値欄、ComboBox、OPENインジケーターも同じ比率で拡大・縮小する。レスポンシブ・リフロー（幅に応じた要素の並べ替え）は行わず、16:9の構図を保ってUI全体を均等に拡大・縮小する。

### UI-3第11単位のDebug拡張サイズとスケーリング

UI-3第11単位では、`isDebug == false`の通常モードと`isDebug == true`のDebugモードをEditor内部のコンパイル時定数で切り替える。

通常モードでは、本節で確定済みの基準`960 × 540`、最小`640 × 360`、最大`1920 × 1080`、固定16:9、既存Componentの論理bounds、および現行の`Editor幅 / 960`によるスケール計算経路を維持する。Debug対応のために通常UIの座標または描画へ1 logical px単位の差を発生させない。

Debugモードでは、次の1枚の論理キャンバスを使用する。

```text
[ 通常UI 960 × 540 ][ DeveloperPanel 540 × 540 ]
```

- 基準Editorサイズは`1500 × 540`とする
- 通常UI領域は`x = 0, y = 0, width = 960, height = 540`とし、既存の960×540論理座標を完全に維持する
- DeveloperPanel領域は`x = 960, y = 0, width = 540, height = 540`とする
- 通常UI領域とDeveloperPanel領域の間に外側の隙間を設けない
- Editor全体の固定アスペクト比は`1500 : 540 = 25 : 9`とする
- 通常UIとDeveloperPanelには同じ`scale`を適用し、1枚の論理キャンバスとして一様に拡大・縮小する
- Debugモードの`scale`は`W / 1500`および`H / 540`の等価な値とする
- 許可する倍率は`2 / 3`以上`2`以下とする
- 最小Editorサイズは`1000 × 360`、初期Editorサイズは`1500 × 540`、最大Editorサイズは`3000 × 1080`とする
- Debugモードの最大幅`3000 px`は内部開発用途に限定して許容し、通常モードの最大`1920 × 1080`は変更しない

Debugモードでも、同一Editorインスタンスが生存している間だけ最後のサイズを維持する。EditorサイズをAudioProcessorValueTreeState、DAWプロジェクト、またはPlugin stateへ保存する処理は追加しない。

### 960×540基準レイアウト

以下を基準Component boundsとする。形式は`x, y, width, height`である。

| 要素 | 種別 | bounds | ラベル文字 |
| --- | --- | --- | --- |
| Threshold | 数値表示欄 | `95, 202, 113, 30` |  |
| Threshold | ロータリー操作部 | `100, 240, 100, 100` |  |
| Threshold | パラメータ名ラベル | `76, 349, 150, 24` | Threshold |
| OPENインジケーター | 表示専用矩形 | `301, 99, 208, 208` |  |
| Trigger Mode | ComboBox | `305, 353, 199, 36` |  |
| Trigger Mode | パラメータ名ラベル | `305, 398, 199, 24` | Trigger Mode |
| Open Time | 数値表示欄 | `604, 95, 113, 30` |  |
| Open Time | ロータリー操作部 | `611, 132, 100, 100` |  |
| Open Time | パラメータ名ラベル | `594, 238, 134, 24` | Open Time |
| Lockout Time | 数値表示欄 | `605, 272, 113, 30` |  |
| Lockout Time | ロータリー操作部 | `611, 308, 100, 100` |  |
| Lockout Time | パラメータ名ラベル | `583, 418, 156, 24` | Lockout Time |
| Dry/Wet | 数値表示欄 | `783, 199, 113, 30` |  |
| Dry/Wet | ロータリー操作部 | `788, 242, 100, 100` |  |
| Dry/Wet | パラメータ名ラベル | `773, 349, 130, 24` | Dry/Wet |
| Note Duration Reference | 背景領域 | `24, 449, 912, 67` |  |
| Note Duration Reference | 左ラベル領域 | `272, 468, 210, 28` | Note Duration Reference |
| Note Duration Reference | 音価領域／第9単位ComboBox | `520, 464, 129, 36` | 初期選択 1/16 |
| Note Duration Reference | 参照表示領域 | `665, 468, 200, 28` | UI-3第7単位の静的表示例は120.97 ms / 124.00 BPM |

- OPENインジケーターには操作部、文字、ラベルを重ねない。動作は第17節を維持し、UI上の最小点灯表示時間は`100 ms`とする
- Trigger Modeの選択肢は第11節どおり`SHOT`、`RETRIG`とする
- 音価の選択肢、初期値、換算方法、表示書式は第18節を維持する
- 各ロータリーパラメータは、数値欄を上、ノブを中央、パラメータ名を下に配置する
- Trigger ModeはComboBoxを上、パラメータ名を下に配置する
- Draft 0.21のUI-3第9単位受入れ中調整では、Trigger Mode ComboBoxのx座標`305`と従来幅`199 logical px`を維持し、高さだけをNDR音価選択ComboBoxと同じ`36 logical px`へ変更する
- Trigger Mode ComboBoxの変更前の垂直中心`370.5`を完全に維持する整数boundsはないため、等距離の`y = 352`と`y = 353`のうち通常の四捨五入に合う`y = 353`を使用し、変更後の垂直中心を`371.0`とする
- NDR音価選択ComboBoxのboundsは`520, 464, 129, 36`のまま変更しない
- Draft 0.16では、Open Time／Lockout Time縦列の6要素をDraft 0.15の座標から一律`20 logical px`上方へ移動した
- Draft 0.17では、残る主要UIであるThreshold一式、OPENインジケーター、Trigger Mode一式、およびDry/Wet一式の9要素をDraft 0.16の座標から一律`20 logical px`上方へ移動する
- Draft 0.17で移動する9要素は、各要素の`x`、`width`、`height`を変更せず、`y`だけを`20 logical px`減らす。各UIグループ内部の並び順、要素間の距離、および視覚的なまとまりを維持する
- Open Time／Lockout Time縦列はDraft 0.16の現行座標を維持し、Draft 0.17では追加移動しない
- メインパネル、外周、既存の縦区切り線、Note Duration Reference帯と同帯内の3要素、およびその他すべての既存UI座標は変更しない
- Note Duration Referenceは通常UIの最下段に横長の帯状領域として配置し、UI-3第7単位では、左ラベル、静的音価、および静的参照表示の3要素を横1行で表示する
- Note Duration Referenceの背景、左ラベル、静的音価、および静的参照表示の正確な基準座標は上表および第19節のUI-3第7単位仕様を正式値とする
- 第18節で定める動的参照表示はUI-3第8単位で扱い、操作可能な音価選択ComboBoxおよびPopupMenuはUI-3第9単位で扱う

### 位置関係

- 左側にThreshold、中央左に大型の矩形OPENインジケーター、その下にTrigger Modeを配置する
- 中央右の上段にOpen Time、下段にLockout Timeを縦並びで配置する。この縦列はDraft 0.16で従来位置から`20 logical px`上方へ移動済みとし、Draft 0.17では追加移動しない
- Draft 0.17では、Threshold一式、OPENインジケーター、Trigger Mode一式、およびDry/Wet一式もDraft 0.16の位置から`20 logical px`上方へ移動し、Note Duration Referenceより上にある主要UI全体を同じ垂直基準へそろえる
- 右側にDry/Wet、左・中央・右の3領域を横断する最下段の帯状領域にNote Duration Referenceを配置する
- 操作可能な要素と表示専用要素を見た目で区別する

UIラベルは以下の表記へ統一する。

- Threshold
- Open Time
- Lockout Time
- Dry/Wet
- Trigger Mode

Dry/Wetの表示例:

- 50 %

## 17. ゲート状態インジケーター

- UI中央左に矩形のOPEN状態インジケーターを1つ配置する
- インジケーターは表示専用とする
- クリック、ドラッグ、値変更などの操作機能を持たない
- OPEN中の点灯色は`#FFAD56`とする
- 点灯時に輝度ブーストを行わない
- 点灯時にグローを使用しない
- ARMED中は暗く表示する
- LOCKOUT中も暗く表示する
- 初期版ではARMEDとLOCKOUTを色分けしない
- プラグインパラメータにはしない
- DAWオートメーション対象にしない
- DAWプロジェクト保存対象にしない
- UI側からDSP状態を変更しない
- 音声スレッドからUIを直接操作しない
- DSP状態はロック不要な方法でUIへ読み取り専用で伝える
- Fade InとFade Outの明るさをサンプル精度で画面表示する必要はない
- 現在OPEN中かどうかを視覚的に確認できることを主目的とする
- UI上の最小点灯表示時間は`100 ms`とする
- DSP上のOPENが`100 ms`未満で終了しても、UI表示だけは点灯開始から`100 ms`以上保持する
- UI表示の保持は、DSP上のOPEN時間、ゲート状態、状態カウンター、ゲート用エンベロープ、および音声出力へ影響させない

### UI-3第2単位から第9単位におけるOPENインジケーター

- UI-3第2単位から第9単位までは、OPENインジケーターを静的な消灯表示のままとする
- 現在の静的表示では、第19節のOPEN消灯色`#242628`を使用し、全体背景色と同じ値とする
- UI-3第9単位まではDSP状態との連動を実装しない
- UI-3第9単位まではOPENインジケーター用の`Timer`、表示用共有状態、および点灯表示保持を実装しない
- 静的表示にも将来の動的表示にも、グロー、影、輝度ブースト、およびアニメーションを追加しない
- OPENインジケーター内へ文字、ラベル、または操作部を追加しない

### UI-3第10単位のOPEN動的連動

UI-3第10単位では、OPENインジケーターをDSP上のOPEN状態へ動的に連動させる。

- 点灯色は`#FFAD56`とする
- 輝度ブーストを行わない
- グローを使用しない
- UI上の最小点灯表示時間は`100 ms`とする
- DSP上のOPENが`100 ms`未満でも、UI表示だけを点灯開始から`100 ms`以上保持する
- UI表示保持によってDSPの実際のゲート時間を延長しない
- UI表示保持によってOPEN、ARMED、LOCKOUTの状態遷移を変更しない
- 現在のbounds、枠、消灯色、および文字を持たない矩形外観を維持する
- APVTSパラメータ、DAW Automation、および状態保存を追加しない
- 960×540基準のboundsは`x = 301, y = 99, width = 208, height = 208`のままとし、第10単位ではレイアウトを変更しない

DSPからUIへの通知は次の方式とする。

- Processorは、現在実際に`GateState::open`であることを示す`std::atomic<bool>`を持つ
- Processorは、実際に`GateState::open`へ入った開始回数を示す`std::atomic<std::uint64_t>`のgeneration counterを持つ
- 64 bit atomicはWindows x64対象でlock-freeであることをコンパイル時に確認する
- Editorは読み取り専用getterを通じて両atomicを読み、非atomicの`gateState`を直接参照しない
- atomicの読み書きは、他のデータを同期する用途ではなく値そのものの通知だけであるため`std::memory_order_relaxed`を使用する
- OPEN開始counterは、`startOpenCycle()`で`openSamples > 0`が確定し、実際に`gateState = GateState::open`へ入る箇所だけで1増加させる
- SHOTとRETRIGの呼び出し側へcounter更新を分散させない
- Open Timeが0サンプルの場合は実際のOPEN状態へ入らないため、counterを増加させず、OPENインジケーターを点灯しない
- 現在OPENのatomic boolは、実際のOPEN開始時に`true`、OPEN終了によるLOCKOUT移行時とDSP state reset時に`false`とする
- OPEN開始counterはProcessorの寿命中に単調増加させ、`prepareToPlay()`、`releaseResources()`、またはDSP state resetで0へ戻さない
- OPEN通知用atomicはAPVTS、DAW Automation、Plugin state、およびパラメータIDへ追加しない
- audio threadでは上記atomicの更新だけを追加し、allocation、mutex、lock、MessageManager、UI Component、sleep、wait、repaint、またはAsyncUpdaterを使用しない

Editor側の表示更新は次の方式とする。

- Editor所有の既存`juce::Timer`1本だけを使用し、`startTimerHz(60)`相当の約60 Hzで動かす
- 毎Timer tickでOPEN開始counterと現在OPENのatomic boolを読み取る
- 前回値と異なるOPEN開始counterを観測した場合は、1回以上の新しいOPEN開始があったものとしてUI表示の保持期限を更新する
- 同一Timer tick間の複数OPENを個別に点滅させる必要はない
- 100 ms保持はEditor／Message Threadだけで管理し、`juce::Time::getMillisecondCounterHiRes()`による単調増加する経過時間を使用する
- Timer tick数だけで100 msを数えない
- 表示条件は、現在DSPがOPEN中、または直近に観測したOPEN開始イベントからUI上の100 ms保持期間内のいずれかとする
- JUCE Timerが遅延して100 msを超えて点灯することは許容するが、UI都合でDSP上のOPENを延長しない
- `OpenIndicatorComponent`は点灯状態が実際に変化した場合だけ自身を`repaint()`し、TimerごとにEditor全体を再描画しない
- 点灯時は既存Paletteの`#FFAD56`、消灯時は`#242628`、枠は`#565B61`を使用し、輝度ブースト、グロー、影、文字、およびアニメーションを追加しない

Editor生成と破棄は次の方式とする。

- 新規Editor生成時は、Processorの現在OPEN開始counterを基準値として保存し、それ以前に完了した過去のOPENイベントを再表示しない
- 基準値を同期した後に現在OPENのatomic boolを確認し、現在OPEN中なら直ちに点灯してEditor生成時点から最低100 ms保持する
- Editorを閉じている間に発生して完了したOPENは、次のEditor生成時に表示しない
- Editor破棄時は既存どおりTimerを停止し、ProcessorのOPEN開始counterと現在OPEN情報を変更しない

Note Duration Referenceとの共存は次の方式とする。

- 単一Timerのcallback自体は約60 Hzとする
- OPEN表示は毎Timer tickで更新する
- Note Duration ReferenceはMessage Thread上の経過時間が前回の周期更新から500 ms以上になった場合だけ再計算する
- Editor生成直後の即時更新、音価変更直後の即時再計算、およびその後の500 msごとのBPM追従を維持する
- Note Duration Referenceを約60 Hzで再計算しない

第10単位の仕様書、ソース実装、Windows x64 Releaseビルド、VST3テスト配置、およびユーザーによるAbleton Live受入れは完了しており、第10単位を正式完了扱いとする。

## 18. テンポ参照表示

通常UIの最下段に、Open TimeとLockout Timeで共有する独立したテンポ参照エリアを1つ配置する。

本節は、Note Duration Referenceの動作をUI-3第7単位から第9単位へ段階的に実装する仕様を定める。UI-3第7単位では静的外観とレイアウトを実装済みとし、UI-3第8単位では固定音価`1/16`のままホストBPMへ動的連動し、UI-3第9単位では通常の音価選択ComboBox／PopupMenuを追加する。UI-3第7単位の正確な静的仕様と受入れ済み外観は、第19節に定める。

パネル名称は`Note Duration Reference`とする。

Note Duration Referenceは、音価を現在の参照BPMに基づいて実時間へ換算し、Open TimeおよびLockout Timeを音楽的な長さと比較するための参照情報を表示するエリアとする。通常のプラグインパラメータ値を編集するための領域ではなく、Open TimeまたはLockout Timeの値そのものを変更する機能ではない。

このパネルには以下を配置する。

- 左ラベル`Note Duration Reference`
- UI-3第8単位では固定音価`1/16`
- UI-3第9単位では固定音価領域を置き換える通常の音価選択ComboBox
- 固定または選択した音価を現在の参照BPMで換算した時間表示
- 換算に使用した参照BPMの表示

左ラベルは受入れ済みの`Note Duration Reference`表記を維持し、すべて大文字の`NOTE DURATION REFERENCE`へ変更しない。独立した見出し行は追加せず、左ラベル、中央の音価領域、および右の参照表示を現在の横1行構成のまま維持する。

UI-3第8単位では音価選択操作を追加せず、中央の`1/16`を固定表示する。UI-3第9単位では音価選択ComboBoxだけをこのパネル内でユーザーが操作する要素とし、換算時間と参照BPMは選択結果とホスト情報に基づく読み取り専用の参照表示とする。

音価選択ComboBoxの選択肢は以下の6つだけとする。

- 1
- 1/2
- 1/4
- 1/8
- 1/12
- 1/16

UI-3第8単位の固定音価は`1/16`とする。UI-3第9単位の初期選択も`1/16`とする。

各表記の意味は以下である。

- 1: 全音符相当、四分音符4個分
- 1/2: 二分音符、四分音符2個分
- 1/4: 四分音符
- 1/8: 八分音符、四分音符の半分
- 1/12: 1拍を3分割した三連符の1個分、四分音符の3分の1
- 1/16: 十六分音符、四分音符の4分の1

計算基準は以下とする。

- 四分音符の長さ（ms） = 60000.0 / BPM
- 1 = 四分音符長 × 4 = 240000.0 / BPM
- 1/2 = 四分音符長 × 2 = 120000.0 / BPM
- 1/4 = 四分音符長 = 60000.0 / BPM
- 1/8 = 四分音符長 × 0.5 = 30000.0 / BPM
- 1/12 = 四分音符長 ÷ 3 = 20000.0 / BPM
- 1/16 = 四分音符長 × 0.25 = 15000.0 / BPM
- UI-3第8単位の固定`1/16`の長さ（ms） = 15000.0 / BPM
- 124 BPMの場合、固定`1/16`は`120.97 ms / 124.00 BPM`と表示する

以下も明記する。

- 小節長ではなく、ホストBPMが示す四分音符の長さを基準に計算する
- 4/4拍子では1が1小節と一致する
- 3/4拍子や5/4拍子では1は小節長を表さない
- 初期版ではホストの拍子記号を使った小節長表示を実装しない
- 変拍子で小節長を知りたい場合は、ユーザーが1/4の表示値を拍数分だけ換算する
- Note Duration ReferenceはOpen TimeおよびLockout Timeの設定値から独立した参照表示とする
- 音価を選んでもOpen TimeとLockout Timeの値を変更しない
- 時間値を音価へスナップしない
- テンポ同期モードとして扱わない
- 新しいEditorが生成されたときだけ、音価選択を`1/16`から開始する
- 同一Editorインスタンスがhide／showされただけの場合は、その時点の音価選択を維持する
- `processBlock()`で観測され、Processorのatomicへ共有されたBPM変更およびテンポオートメーションへ追従する
- BPM取得不能時にゼロ除算を起こさない

### テンポ取得と表示更新

UI-3第8単位では、BPM取得と共有を次の方式で実装する。

- Processorに単一の`std::atomic<double>`を持たせる
- atomicの初期値およびBPM未取得状態にはquiet NaNを使用する
- BPM値と有効フラグを別々のatomicへ分けない
- APVTSを経由してBPMを共有しない
- BPMをDAW Automationまたは状態保存の対象にしない
- 固定JUCEの`AudioProcessor::getPlayHead()`、`AudioPlayHead::getPosition()`、および`PositionInfo::getBpm()`を使用する
- 非推奨の`CurrentPositionInfo`および`getCurrentPosition()`は使用しない
- Audio Threadは各`processBlock()`につき1回だけPlayHeadとBPMを確認する
- BPM取得はサンプル単位のDSPループ外で行い、既存の1サンプル内処理順序を変更しない
- 各`processBlock()`につき、判定後の正常なBPMまたはquiet NaNのどちらか一方をatomicへ正確に1回保存する
- 有効なBPMは、表示用に丸めていないホスト提供の元の値を保存する
- BPMは有限かつ0より大きい場合だけ有効とする

次のいずれかに該当する場合は、quiet NaNを保存する。

- `getPlayHead()`が`nullptr`を返す
- `getPosition()`が位置情報を返さない
- `PositionInfo::getBpm()`がBPMを返さない
- BPMが0以下である
- BPMがNaNである
- BPMが正または負の無限大である

Audio ThreadとMessage Threadの境界では、次を守る。

- UI側はProcessorのatomicを読み取るだけとする
- UI側からホスト、`AudioPlayHead`、`getPosition()`、または`getBpm()`へ問い合わせない
- ロック、待機、動的メモリ確保、および`ChangeBroadcaster`を使用しない
- 明示的なテンポ変更イベントを使用せず、atomicから読み取った値の変化によって表示更新を行う
- 音価からミリ秒への換算には、atomicから読み取った表示用に丸める前のBPM値を使用する
- ホストの再生中または停止中であること自体を、参照BPMの表示条件または有効条件にしない
- 停止中も`processBlock()`が呼ばれ、ホストから有効なBPMが提供される限り、その値を参照BPM表示と音価換算へ使用する

#### 停止中にprocessBlockが呼ばれない場合

ホストが停止中に`processBlock()`を呼ばない場合、Processorは新しいBPM状態を観測できない。この場合は次のとおりとする。

- Processorのatomicは最後に共有されたBPMまたはquiet NaNを保持する
- Message Thread側で経過時間を理由にBPMを無効化しない
- 「停止して一定時間経過したら取得不能表示へ変える」タイムアウト機能を実装しない
- Message ThreadからPlayHeadを取得しない
- `processBlock()`が再開した時点でBPMが取得不能または無効なら、そのブロックでquiet NaNへ更新する

#### Editor生成直後、音価変更直後、約60 Hz Timer、および500 ms更新

- EditorはTimerを1本だけ所有する。UI-3第10単位以降は同Timerを約60 Hzで動かし、Note Duration Referenceの更新だけをMessage Thread上の経過時間で500 msごとに間引く
- Editor生成時は、最初のTimer callbackを待たず、Processorのatomicを一度直ちに読み取る
- 直ちに読み取ったBPMが有効なら、固定`1/16`の換算時間とBPMを表示する
- 未取得または無効なら、`--.-- ms / ---.-- BPM`を直ちに表示する
- 即時表示更新を行った後、単一の約60 Hz Timerを開始し、次のNDR周期更新は500 ms以上経過してから行う
- Editorを閉じるときはTimerを停止する
- Editorを閉じている間も、ホストが`processBlock()`を呼ぶ限りProcessor側のBPM更新は継続する
- Editorを再度開いた場合も、Processorが保持する最新状態をTimer開始前に直ちに表示する
- Editorの構築完了後に、UI-3第7単位の静的テスト文字列`120.97 ms / 124.00 BPM`が古い値として残った状態にしない
- その後は同Timer内で500 ms以上経過した場合だけatomicを読み、UI-3第8単位では固定`1/16`、UI-3第9単位では現在選択中の音価について表示を再計算する
- UI-3第9単位では、音価選択ComboBoxの変更通知から既存の表示更新処理を直ちに呼び、次の500 ms周期のNDR更新を待たずに現在選択中の音価へ再計算する
- 音価変更直後の即時再計算時にNDRの経過時間基準も更新し、その後500 ms以上経過してから次の周期更新を行う
- 単一Timerは音価変更後も停止または再開せず、Processorから共有されるBPM変更への500 ms周期の追従を従来どおり継続する
- 最終表示文字列が前回から変化した場合だけ、参照表示Labelを更新して再描画する
- Ableton Liveの停止中に`processBlock()`が継続し、有効なBPMが提供される場合は、次の500 ms周期のNDR更新で表示と換算が追従することを受入れ条件とする

### 表示形式

換算時間と参照BPMは、同じ行に次の形式で表示する。

```text
<換算時間> ms / <参照BPM> BPM
```

- 区切りには、前後に半角スペースを付けた半角スラッシュを使用する
- 換算時間は小数点以下2桁固定で表示する
- 換算時間の数値と`ms`の間には半角スペースを入れる
- 参照BPMは小数点以下2桁固定で表示し、小数点以下3桁目を四捨五入する
- 表示例は`120.97 ms / 124.00 BPM`とする
- UI-3第8単位の正常時は、固定`1/16`について`<換算時間> ms / <参照BPM> BPM`の形式で表示する
- ホストからBPMを取得できない場合、ホストがBPMを提供しない場合、BPMが0以下の場合、またはBPMがNaNもしくは無限大の場合、換算時間は`--.-- ms`、参照BPMは`---.-- BPM`と表示する
- BPM取得不能時の同一行表示は`--.-- ms / ---.-- BPM`とする
- UI-3第7単位では動的な取得可否判定および表示切り替えを行わず、UI-3第8単位から上記のBPM取得不能時表示を使用する

### 読み取り専用と視覚的な区別

- 換算時間と参照BPMは読み取り専用の情報テキストとして表示する
- 換算時間と参照BPMへ直接入力できないようにする
- 換算時間と参照BPMは編集モードへ移行しない
- Note Duration Referenceの要素は通常のプラグインパラメータではない
- 音価選択ComboBox、換算時間、参照BPMのいずれもAudioProcessorValueTreeStateへ登録しない
- DAWオートメーション対象にしない
- DAWプロジェクト保存対象にしない
- 換算時間と参照BPMをSliderのTextBoxとして扱わない
- 換算時間と参照BPMにUI-2のSafeTextSliderを使用しない
- 換算時間と参照BPMにParameterTextParserを使用しない
- 換算時間と参照BPMは、Return、Escape、フォーカス喪失による数値編集の対象ではない
- UI-3第8単位では、このパネル内に操作可能な要素を追加しない
- UI-3第9単位では、音価選択ComboBoxだけをこのパネル内で操作可能な要素とする
- Note Duration Reference全体を、通常のパラメータ操作部とは異なる独立パネルとして描画する
- メインパネルの背景色`#2E3134`とは異なるパネル背景を持たせる
- Draft 0.11で確定したUI-3カラーパレットの範囲内で表現し、新しい色を追加しない
- パネル背景は`Palette::wholeBackground`とし、実際の色は`#242628`とする。実装時は既存のPalette定数を使用し、Component内へ色コードを重複記述しない
- 換算時間と参照BPMを、編集可能な数値TextBoxと誤認しにくい外観にする
- 換算時間と参照BPMには、通常のパラメータTextBoxと同じ入力欄風の枠や背景を使用しない
- UI-3第9単位の音価選択ComboBoxは、操作可能な通常のプルダウンとして判別できる外観を維持する
- 左ラベルは受入れ済みの`Note Duration Reference`を表示し、独立した見出し行を追加しない
- 参照表示のフォントウェイトはRegularとする
- BPM表示、音価選択ComboBox内の音価名、および換算時間は、原則として同じRegularウェイトへ統一する

### UI-3第7単位の実装済み範囲

- UI-3第7単位では、Note Duration Referenceの静的外観とレイアウトだけを実装した
- 左ラベルとして`Note Duration Reference`を、静的音価として`1/16`を、静的参照表示として`120.97 ms / 124.00 BPM`を固定表示した
- 上記3つの文字列は第7単位の外観確認用固定表示であり、ホストBPM、音価選択、Open Time、またはLockout Timeから取得・計算した値ではない
- 中央の静的音価領域は、UI-3第9単位で音価選択ComboBoxへ置き換える位置を示す
- UI-3第7単位ではホストからBPMを取得せず、音価からmsへの実計算を行わず、参照表示を動的更新しない
- UI-3第7単位では音価選択ComboBoxおよびPopupMenuを実装せず、音価選択の操作を受け付けない
- BPM取得、固定`1/16`のms換算、BPM取得不能時の表示切り替え、および動的更新はUI-3第8単位で扱う
- 音価選択ComboBox、PopupMenu、および6音価の選択切り替えはUI-3第9単位で扱う

### UI-3第8単位の実装範囲（完了済み）

UI-3第8単位は、固定音価`1/16`のBPM動的連動だけを実装し、2026-08-07のWindows x64 ReleaseビルドおよびAbleton Live手動受入れをもって完了済みとする。

第8単位に含めるものは次のとおりとする。

- `processBlock()`でのPlayHeadおよびBPM取得
- BPMが有限かつ0より大きいかの検証
- 単一`std::atomic<double>`とquiet NaNによるAudio ThreadからMessage ThreadへのBPM共有
- Editor所有の500 ms Timer
- 固定音価`1/16`のms換算
- BPMおよびmsの動的表示
- BPM取得不能時の`--.-- ms / ---.-- BPM`表示
- Editor生成直後の即時表示更新
- Editor開閉に伴うTimerの開始と停止

第8単位に含めないものは次のとおりとする。

- 音価選択ComboBoxまたはPopupMenu
- 6音価の選択切り替え
- OPENインジケーターの動的連動
- OPEN状態またはOPENイベントの共有方法
- Open TimeまたはLockout Timeへの値の転送
- APVTSパラメータ追加
- DAW Automation追加
- 状態保存追加
- ゲートDSP、状態機械、ゲート時間、または音声出力の変更
- 現在のNDRのbounds、背景色、枠、区切り線、フォント、文字色、横1行レイアウト、またはその他の既存外観の変更

### UI-3第9単位の音価選択（完了済み）

UI-3第9単位では、中央の固定`1/16`表示を通常のComboBox／PopupMenuによるプルダウンへ置き換え、6音価を切り替えられるようにする。

- 特殊な独自選択Componentは使用しない
- 新規LookAndFeelクラスを作成せず、既存`TimeGateLookAndFeel`のComboBox／PopupMenu描画を再利用する
- 閉じた音価選択ComboBoxとPopupMenuは、Trigger Mode ComboBox／PopupMenuと同じ箱型外観、既存Palette、および状態表示を使用する
- NDRだけのための新色を追加しない
- 音価選択ComboBoxの960×540基準boundsは、現在の中央音価領域と同じ`x = 520, y = 464, width = 129, height = 36`とする
- 左ラベル、音価選択ComboBox、および右の参照表示からなる既存の横1行レイアウトと各要素間隔を変更しない
- Ableton Live受入れ中調整として、Trigger Mode ComboBoxは`x = 305, y = 353, width = 199, height = 36`とし、x座標と従来幅を維持したままNDR音価選択ComboBoxと高さ`36 logical px`へ統一する
- NDR音価選択ComboBoxのbounds`520, 464, 129, 36`は変更しない
- 両ComboBoxのPopupMenu項目高は現在boundsと既存JUCE／LookAndFeelの標準挙動を使用し、項目高の変化を抑制する専用処理または個別の固定処理を追加しない
- 選択肢は`1`、`1/2`、`1/4`、`1/8`、`1/12`、`1/16`の6音価だけとし、この順序で表示する
- 初期選択は`1/16`とする
- 6音価の換算式は、`1`を`240000.0 / BPM`、`1/2`を`120000.0 / BPM`、`1/4`を`60000.0 / BPM`、`1/8`を`30000.0 / BPM`、`1/12`を`20000.0 / BPM`、`1/16`を`15000.0 / BPM`とする
- 選択中の音価だけを現在の未丸めBPMから換算して右の参照表示へ反映する
- 音価変更時は既存の表示更新処理を直ちに呼び、次の500 ms周期のNDR更新を待たずに右の参照表示を再計算する
- UI-3第10単位以降は単一の約60 Hz Timerを継続し、Processorから共有されるBPM変更へのNDR追従だけをMessage Thread上の経過時間で500 ms周期へ間引く
- BPM取得不能中に音価を変更した場合は`--.-- ms / ---.-- BPM`を維持し、後で有効なBPMを取得したときは、その時点で選択中の音価を使用して次の500 ms周期のNDR更新時に再計算する
- 音価選択はEditorローカル状態だけで保持し、Processorへ保存しない
- 新しいEditorが生成されたときだけ初期値`1/16`を選択する
- 同一Editorインスタンスがhide／showされただけの場合は、その時点の選択を維持する
- 音価選択ComboBoxをAPVTSパラメータにしない
- 音価選択ComboBox用のAPVTS Attachmentを作成しない
- DAW Automation対象にしない
- Plugin stateおよびDAWプロジェクト保存対象にしない
- 音価選択によってOpen TimeまたはLockout Timeを変更しない
- 時間値を選択音価へスナップせず、テンポ同期モードとして扱わない
- Trigger Mode固有のAPVTS Attachment、項目、選択処理、およびDSP処理を音価選択へ再利用しない

上記の外観、bounds、PopupMenuの標準挙動、6音価、換算式、初期選択、即時更新、Timer継続、およびEditorローカル状態の扱いには未決事項を残さない。高さ統一後のWindows x64 Release再ビルドとAbleton Live最終受入れは完了しており、本単位を正式完了とする。次工程はUI-3第10単位「OPENインジケーターの動的連動」とする。

## 19. UI描画方針

- PNG、JPEGなどの画像素材を使用しない
- 背景パネル、ノブ、プルダウン、枠、値表示、インジケーターは、JUCEのベクター描画とLookAndFeelで構築する
- 将来も背景パネルやノブ用のPNG画像を追加しない
- リアル機材を再現するための金属質感、木材質感、ネジ、写真風表現などは使用しない
- Ableton Liveと同一のデザインにはしない
- Ableton Liveに近い整理された操作感を参考にしつつ、オリジナルデザインとする
- 灰色を基調とする
- 強調色としてオレンジを使用する
- ゲート状態インジケーターの点灯色には`#FFAD56`を使用する
- 高DPI環境でもぼやけないこと
- 装飾より操作性、数値の読みやすさ、現在状態の分かりやすさを優先する

### UI共通フォント方針

- UI全体のフォントファミリーは、JUCE既定のサンセリフ系システムフォントを使用する
- 特定のフォント名を指定せず、外部フォントファイルを追加または同梱しない
- 各ComponentはJUCE既定のフォントファミリーを維持し、必要なフォント高とウェイトだけを個別仕様で明示する
- フォントウェイトおよびスタイルは原則としてRegular／plainとし、例外はComponentごとの個別仕様で明示する
- 960×540および640×360で、文字化け、文字欠け、および配置崩れがないことを受入れ条件とする
- 必要に応じてWindowsの表示倍率を変更した環境でも外観を確認する

### UI-3カラーパレット

UI-3では以下の色を使用する。16進カラーは大文字表記に統一する。

| 用途 | 色 |
| --- | --- |
| 全体背景 | `#242628` |
| パネル | `#2E3134` |
| 値欄・ComboBox内部 | `#17191B` |
| 通常枠・区切り線 | `#565B61` |
| 主文字 | `#ECEDEF` |
| 補助文字 | `#A6ABB1` |
| オレンジ強調 | `#F29A2E` |
| hover時オレンジ | `#FFAE42` |
| OPEN消灯色（全体背景色と同じ） | `#242628` |
| UI-3第10単位のOPEN点灯色 | `#FFAD56` |

上記10色をUI-3実装時の一次定義として使用し、各Component内へ同じ色値を重複定義しない。

### UI-3第2単位の基礎面描画仕様

UI-3第2単位では、960×540論理ルートの背景、1枚のメインパネル、2本の縦区切り線、および静的なOPEN消灯外観だけを描画する。既存Componentのbounds、追加順、および親子関係は変更しない。

#### 960×540論理ルート

- 論理ルート全面のboundsは`x = 0, y = 0, width = 960, height = 540`とする
- 論理ルート全面を、UI-3カラーパレットの全体背景色`#242628`で描画する

#### メインパネル

UI-3第2単位では、複数の小さなカード型パネルを作らず、1枚のメインパネルだけを描画する。

- boundsは`x = 24, y = 24, width = 912, height = 492`とする
- 塗り色は、UI-3カラーパレットのパネル色`#2E3134`とする
- 外枠色は、UI-3カラーパレットの通常枠・区切り線色`#565B61`とする
- 外枠幅は`1.0 logical px`とする
- 外枠はパネルboundsの内側に描画する
- 角丸は使用しない
- 角丸半径は`0 logical px`とする

#### 縦区切り線

メインパネル内部を、左、中央、右の3領域へ分ける。

1本目は以下のとおりとする。

- 中心座標は`x = 256`とする
- 開始座標は`y = 24`とする
- 終了座標は`y = 516`とする

2本目は以下のとおりとする。

- 中心座標は`x = 560`とする
- 開始座標は`y = 24`とする
- 終了座標は`y = 516`とする

2本の縦区切り線の共通仕様は以下のとおりとする。

- 色は、UI-3カラーパレットの通常枠・区切り線色`#565B61`とする
- 線幅は`1.0 logical px`とする
- 水平区切り線はUI-3第2単位では描画しない
- UI-3第7単位の最終外観では、`x = 256`および`x = 560`の縦区切り線のうちNote Duration Reference背景領域と重なる部分を、同背景の描画によって覆い、Note Duration Reference内部へ表示しない。2本の縦区切り線自体の基準座標は変更しない

3領域の概念上の用途は以下のとおりとする。

- 左領域にはThresholdを配置する
- 中央領域にはOPENインジケーターとTrigger Modeを配置する
- 右領域にはOpen Time、Lockout Time、およびDry/Wetを配置する。Note Duration ReferenceはUI-3第7単位で左・中央・右の3領域を横断する最下段の帯状領域へ配置する

この領域分割は基礎面の描画だけを定めるものであり、第16節で確定済みの各Componentのboundsを変更しない。

#### UI-3第2単位で描画しない個別パネル

UI-3第2単位では、以下を描画しない。

- Threshold専用の小パネル
- OPEN専用の外側パネル
- Trigger Mode専用パネル
- Open Time専用パネル
- Lockout Time専用パネル
- Dry/Wet専用パネル
- Note Duration Reference専用パネル
- 値欄背景
- ComboBox背景

値欄の外観はUI-3第5単位で、Trigger Mode ComboBoxの外観はUI-3第6単位で確定した。Note Duration Referenceの静的外観とレイアウトはUI-3第7単位で確定し、固定`1/16`のBPM動的連動はUI-3第8単位、音価選択はUI-3第9単位で扱う。OPENインジケーターの動的連動はUI-3第10単位で扱う。

#### OPENインジケーターの静的消灯外観

Draft 0.17で確定した現行のOPENインジケーターboundsを使用する。

- boundsは`x = 301, y = 99, width = 208, height = 208`とする
- 消灯時の塗り色は、UI-3カラーパレットのOPEN消灯色`#242628`とし、全体背景色と同じ値とする
- 枠色は、UI-3カラーパレットの通常枠・区切り線色`#565B61`とする
- 枠幅は`1.0 logical px`とする
- 枠はboundsの内側に描画する
- 角丸は使用しない
- 角丸半径は`0 logical px`とする
- UI-3第2単位では常に消灯状態とする
- Ableton Liveでの受入れ結果に基づき、UI-3第2単位ではインジケーター内に「OPEN」文字を表示しない
- 消灯時は、塗り色`#242628`と枠色`#565B61`だけで構成する
- 現時点では、文字列、`Label`、および追加`Component`を新設しない
- UI-3第10単位のDSP連動および点灯実装でも、文字またはラベルを追加しない
- UI-3第9単位まではDSP状態を参照しない
- UI-3第9単位まではOPENインジケーター用の`Timer`または表示用共有状態を追加しない
- 静的表示およびUI-3第10単位の動的表示のどちらにも、グロー、影、輝度ブースト、およびアニメーションを追加しない
- UI-3第10単位のOPEN点灯色は`#FFAD56`とする

### UI-3第3単位の静的パラメータ名Label文字仕様

UI-3第3単位では、以下の5個の静的パラメータ名Labelを共通の補助文字階層として扱う。

- `Threshold`
- `Open Time`
- `Lockout Time`
- `Dry/Wet`
- `Trigger Mode`

5個のLabelの共通仕様は以下のとおりとする。

- 文字色は`Palette::secondaryText`とし、実際の色は`#A6ABB1`とする
- 960×540における基準フォント高は`15.0 logical px`とする
- フォントファミリー、ウェイト、およびスタイルは現行のJUCE既定を維持する
- 5個のLabel間に文字色、フォント高、ウェイト、およびスタイルの差を付けない
- 文字揃えは中央揃えを維持する
- 既存の親Componentの変形により、UI全体と同じ比率で拡大・縮小する
- Slider TextBoxの内部Label、ComboBox内部文字、およびPopupMenu文字はUI-3第3単位の対象外とし、変更しない
- OPENインジケーター内に文字を追加しない
- この決定は上記5個の静的パラメータ名Labelだけに適用する。UI全体のフォントファミリーと原則のウェイトおよびスタイルは第19節のUI共通フォント方針に従い、Slider TextBoxはUI-3第5単位の個別仕様に、Trigger Mode ComboBoxおよびそのPopupMenuはUI-3第6単位の個別仕様に、Note Duration Referenceの静的文字はUI-3第7単位の個別仕様に従う。これらを除く文字の基準フォント高は引き続き未決事項とする

#### 2026-08-06 Ableton Live受入れ結果

Releaseビルド済みVST3をAbleton Liveで確認し、UI-3第3単位の外観を正式に受け入れた。

- 960×540の基準サイズで合格とする
- 640×360の最小サイズで合格とする
- `Threshold`、`Open Time`、`Lockout Time`、`Dry/Wet`、`Trigger Mode`の5個の静的パラメータ名Labelが、`Palette::secondaryText`の`#A6ABB1`で統一されていることを確認した
- 5個のLabelの文字サイズ、ウェイト、および中央揃えが統一されていることを確認した
- 640×360でも文字の欠け、重なり、および位置ずれがないことを確認した
- Sliderの値文字、`SHOT`／`RETRIG`、OPENインジケーター、背景、枠、区切り線、およびノブ外観に回帰がないことを確認した

### UI-3第4単位のロータリーノブ静的描画仕様

UI-3第4単位では、以下の4個のロータリーSliderを同一の静的デザインとする。

- `thresholdSlider`
- `openTimeSlider`
- `lockoutTimeSlider`
- `dryWetSlider`

#### 描画領域と角度

- 960×540基準で描画直径を`100.0 logical px`とする
- 描画直径は`min (100.0f, width, height)`とし、渡された領域が100 logical px未満の場合は幅と高さの小さい方へ収める
- `drawRotarySlider()`へ渡された領域内で、水平方向は中央、垂直方向は下端へ揃える
- 開始角は`1.2π`、終了角は`2.8π`、総可動角は288度とする
- `stopAtEnd`は`true`とする
- 描画に使用する正規化位置は`0.0`～`1.0`へ収める
- 640×360では既存の親Componentの変形によりUI全体と同じ比率で縮小する

#### 描画要素

描画順は、中心円、背景円弧、値円弧、ポインターの順とする。

背景円弧は以下のとおりとする。

- 色は`Palette::borderAndSeparator`とし、実際の色は`#565B61`とする
- 半径は描画直径の`0.44`倍とする
- 線幅は描画直径の`0.04`倍とする
- 線端はroundとする

値円弧は以下のとおりとする。

- 色は`Palette::orangeAccent`とし、実際の色は`#F29A2E`とする
- 半径と線幅は背景円弧と同じとする
- 最小角から現在値に対応する角度まで描画する
- 最小値ではゼロ長の値円弧を描画しない

中心円は以下のとおりとする。

- 色は`Palette::valueAndComboBoxInterior`とし、実際の色は`#17191B`とする
- 半径は描画直径の`0.31`倍とする
- 塗りだけとし、外枠は描画しない

ポインターは以下のとおりとする。

- 色は`Palette::primaryText`とし、実際の色は`#ECEDEF`とする
- 現在角度を示す短い放射状ラインとする
- 中心から描画直径の`0.08`倍の位置で開始し、`0.27`倍の位置で終了する
- 線幅は描画直径の`0.02`倍とする
- 線端はroundとする
- 最小値でも開始角を示す

#### 状態表示と変更範囲

- hover、drag、およびkeyboard focusによる色または形状の変化は付けない
- Disabled時だけ、中心円、背景円弧、値円弧、およびポインターへ使用する各Palette色のalphaを50%とする
- Slider TextBox、値文字、直接入力、bounds、range、interval、skew、マウス感度、ドラッグ方式、Attachment、およびAutomationは変更しない
- 独自UI操作マッピングは本単位の対象外とし、引き続き未決事項とする

#### 2026-08-06 Ableton Live受入れ結果

Releaseビルド済みVST3をAbleton Liveで確認し、UI-3第4単位の外観を正式に受け入れた。

- 960×540の基準サイズで合格した
- 640×360の最小サイズで合格した
- `Threshold`、`Open Time`、`Lockout Time`、`Dry/Wet`の4ノブが、同じ描画直径、円弧線幅、および中心円サイズで統一されていることを確認した
- 背景円弧が`Palette::borderAndSeparator`の`#565B61`で描画されていることを確認した
- 値円弧が`Palette::orangeAccent`の`#F29A2E`で描画されていることを確認した
- 中心円が`Palette::valueAndComboBoxInterior`の`#17191B`で描画されていることを確認した
- ポインターが`Palette::primaryText`の`#ECEDEF`で描画されていることを確認した
- `Dry/Wet`操作時に値円弧とポインターが正しく追従することを確認した
- 640×360でも円弧、中心円、およびポインターが明瞭であることを確認した
- 数値欄、静的Label、`SHOT`、OPEN領域、背景、枠、および区切り線に回帰がないことを確認した
- ノブと数値欄、およびパラメータ名に欠け、重なり、位置ずれがないことを確認した

### UI-3第5単位のSlider TextBox外観仕様

UI-3第5単位では、以下の4個のSlider TextBoxを同一デザインとする。

- `thresholdSlider`のTextBox
- `openTimeSlider`のTextBox
- `lockoutTimeSlider`のTextBox
- `dryWetSlider`のTextBox

#### 対象と共通外観

- boundsは第16節で確定済みの`113 × 30 logical px`を維持する
- `TextBoxAbove`を維持する
- 編集可能状態を維持する
- フォントファミリーは現行のJUCE既定を維持する
- フォントスタイルはplainとする
- 960×540における基準フォント高は`15.0 logical px`とする
- 通常時と編集中の両方で、文字を水平および垂直方向の中央へ揃える
- 960×540を基準とし、既存の親Componentの変形によりUI全体と同じ比率で拡大・縮小する

#### 通常表示と編集表示

- 背景色は`Palette::valueAndComboBoxInterior`とし、実際の色は`#17191B`、alphaは100%とする
- 通常文字、編集文字、および選択文字の色は`Palette::primaryText`とし、実際の色は`#ECEDEF`とする
- 通常枠と編集focus枠の色は`Palette::borderAndSeparator`とし、実際の色は`#565B61`とする
- 通常枠幅は`1.0 logical px`とする
- 編集focus枠幅は`2.0 logical px`とする
- 角丸は使用しない
- 選択範囲の色は`Palette::orangeAccent`の`#F29A2E`とし、alphaは40%とする
- キャレットの色は`Palette::orangeAccent`の`#F29A2E`とし、alphaは100%とする
- hover時の外観変化は付けない
- Disabled時は文字と枠だけを50% alphaとし、背景は不透明のまま維持する

#### 状態表示と変更範囲

- 第6節、第8節、および第9節で確定済みの表示書式、直接入力、全文一致検証、不正入力時の値維持と表示復元を変更しない
- Slider TextBoxのbounds、Sliderのrange、interval、skew、マウス感度、ドラッグ方式、Attachment、APVTS、およびAutomationを変更しない
- ロータリーノブ、静的パラメータ名Label、ComboBox、PopupMenu、およびOPENインジケーターを変更しない
- UI-3第5単位ではBPM表示およびNote Duration Referenceを実装しない

#### 2026-08-07 Ableton Live受入れ結果

Releaseビルド済みVST3をAbleton Liveで確認し、UI-3第5単位の外観および既存の直接入力動作を正式に受け入れた。

- 960×540の基準サイズで合格した
- 640×360の最小サイズで合格した
- `thresholdSlider`、`openTimeSlider`、`lockoutTimeSlider`、`dryWetSlider`の4個のSlider TextBoxが、背景`#17191B`、文字`#ECEDEF`、枠`#565B61`、選択範囲`#F29A2E`の40% alpha、キャレット`#F29A2E`で統一されていることを確認した
- 通常表示と編集中の両方で、文字が水平および垂直方向の中央へ揃っていることを確認した
- 編集開始時に文字の位置ずれ、および背景色の不自然な切り替わりがないことを確認した
- 960×540と640×360の両方で、TextBoxおよび文字に欠け、重なり、位置ずれがないことを確認した
- `Dry/Wet`へ`200`を入力すると`100 %`へ制限され、続けて`50.5`および`abc`を入力すると不正入力として拒否され、現在値の`100 %`が復元されることを確認した
- Returnキーによる確定、全文一致検証、および不正入力時の表示復元が従来どおり動作することを確認した
- ロータリーノブ、静的パラメータ名Label、`SHOT`、OPEN領域、背景、枠、および区切り線に回帰がないことを確認した

### UI-3第6単位のTrigger Mode ComboBox／PopupMenu外観仕様

UI-3第6単位では、既存の`triggerModeComboBox`と、同ComboBoxから開くJUCEの`PopupMenu`だけを対象とする。第11節で確定済みのTrigger Modeのパラメータ動作、第16節で確定済みのbounds、および既存のUI全体スケーリング規則は変更しない。

#### 閉じたTrigger Mode ComboBox

- 背景色は`Palette::valueAndComboBoxInterior`とし、実際の色は`#17191B`とする
- 通常枠色は`Palette::borderAndSeparator`とし、実際の色は`#565B61`とする
- 枠幅は`1.0 logical px`とする
- 角丸半径は`3.0 logical px`とする
- フォントはJUCE既定のサンセリフ系とする
- フォントのウェイトおよびスタイルはRegular／plainとする
- 960×540における基準フォント高は`16.0 logical px`とする
- 文字色は`Palette::primaryText`とし、実際の色は`#ECEDEF`とする
- 文字は左揃えとする
- 左内側余白は`10.0 logical px`とする
- 現在値として`SHOT`または`RETRIG`だけを表示する
- 右端約`28.0 logical px`を矢印領域とする
- 矢印は塗りつぶし三角形ではなく、細い下向きシェブロンとする
- 通常矢印色は`Palette::secondaryText`とし、実際の色は`#A6ABB1`とする

#### ComboBoxの状態表示

- hover中は、枠と矢印を`Palette::orangeHover`の`#FFAE42`とする
- keyboard focus中は、枠と矢印を`Palette::orangeAccent`の`#F29A2E`とする
- PopupMenu表示中または押下中は、枠と矢印を`Palette::orangeAccent`の`#F29A2E`とする
- hover、keyboard focus、PopupMenu表示中、および押下中が競合する場合は、PopupMenu表示中／押下中およびkeyboard focusの`#F29A2E`を優先する
- 背景色と文字色は状態によって変更しない
- 追加のfocusリング、グロー、影、およびアニメーションは使用しない
- Disabled時は、背景、枠、文字、および矢印を含む全体を50%相当のalphaで表示する

#### PopupMenu

- JUCE独自`PopupMenu`を使用し、Windowsネイティブメニューへ置き換えない
- 背景色は`Palette::valueAndComboBoxInterior`とし、実際の色は`#17191B`とする
- 外枠色は`Palette::borderAndSeparator`とし、実際の色は`#565B61`とする
- 外枠幅は`1.0 logical px`とする
- フォントはJUCE既定のサンセリフ系とする
- フォントのウェイトおよびスタイルはRegular／plainとする
- 960×540における基準フォント高は`16.0 logical px`とする
- 通常文字色は`Palette::primaryText`とし、実際の色は`#ECEDEF`とする
- UI-3第6単位の受入れ時点の項目高は`29.0 logical px`である。Draft 0.21のUI-3第9単位受入れ中調整後は、両ComboBoxの高さ`36 logical px`と既存JUCE／LookAndFeelの標準挙動に従い、Trigger Modeだけを`29.0 logical px`へ固定する専用処理は追加しない
- 項目は`SHOT`、`RETRIG`の2項目とし、順序は`SHOT`、`RETRIG`とする
- hover／highlight背景色は`Palette::orangeHover`とし、実際の色は`#FFAE42`とする
- hover／highlight文字色は`Palette::valueAndComboBoxInterior`とし、実際の色は`#17191B`とする
- 現在選択項目にはJUCE既定のtickを残す
- 通常背景上のtick色は`Palette::orangeAccent`とし、実際の色は`#F29A2E`とする
- highlight背景上のtick色は`Palette::valueAndComboBoxInterior`とし、実際の色は`#17191B`とする
- PopupMenuの幅はComboBoxと同幅になるJUCE既定動作を維持する
- 1列表示を維持する
- 下側の空きが不足した場合の上側への自動反転を維持する
- PopupMenuをプラグイン内部へ強制的に閉じ込めない
- 独自の影は追加しない
- 現在選択項目の初期highlightとtick生成、keyboard操作、および選択通知はJUCE既定動作を維持する
- separator、disabled項目、sub-menu、およびアイコンが渡された項目のJUCE既定の意味を維持する
- 960×540を基準とし、640×360では既存のUI全体スケーリングへ追従する

#### 明示的な非対象

- DSP
- Trigger Modeの項目名、項目ID、および項目順
- `triggerMode`パラメータID
- APVTSおよび`ComboBoxAttachment`
- 状態保存復元
- ComboBoxの配置およびbounds
- 他のComboBoxへの汎用化
- OPENインジケーターの動的連動
- Note Duration Reference
- BPM取得および表示
- keyboard操作の新規設計
- アニメーション

#### 2026-08-07 Ableton Live受入れ結果

Releaseビルド済みのWindows版VST3をローカルVST3テスト配置先へ配置し、Ableton LiveでUI-3第6単位の外観を確認した。

確認環境は以下のとおりとする。

- 基準サイズ`960 × 540`
- 最小サイズ`640 × 360`
- Windows版VST3
- Ableton Live
- テスト配置先`S:\VST3\SpinnageFactory`

受入れ結果は以下のとおりとする。

- 閉じたComboBoxの背景、枠、文字、および下向きシェブロンが仕様どおり表示されることを確認した
- 通常、hover、およびfocus／PopupMenu表示中の各状態が仕様どおり表示されることを確認した
- PopupMenuの背景、外枠、文字、highlight、およびtickが仕様どおり表示されることを確認した
- 項目が`SHOT`、`RETRIG`の順序で表示されることを確認した
- 現在値を示すtickが表示されることを確認した
- hover時にはhighlightだけがhover中の項目へ移動し、現在値のtick位置は変わらないことを確認した
- `SHOT`または`RETRIG`を選択すると、閉じたComboBoxの表示が選択結果へ更新されることを確認した
- 選択後にPopupMenuを再度開くと、現在値に対応する項目へtick位置が更新されることを確認した
- `960 × 540`で文字、枠、およびシェブロンが正常に表示されることを確認した
- `640 × 360`で文字、枠、およびシェブロンが正常に表示されることを確認した
- PopupMenuに欠け、重なり、および画面外への見切れがないことを確認した
- ロータリーノブ、Slider TextBox、静的パラメータ名Label、およびOPENインジケーターの外観に回帰がないことを確認した

以上の確認項目はすべて合格とし、UI-3第6単位は完了済みとする。

### UI-3第7単位のNote Duration Reference静的外観・レイアウト仕様

UI-3第7単位では、Note Duration Referenceの静的外観とレイアウトだけを実装する。ホストBPM、計算結果、操作状態、およびDSP状態には接続しない。

#### 名称と表示構成

- セクション名は`Note Duration Reference`とする
- Note Duration Referenceは、通常UI最下部の独立した横長の帯状領域として表示する
- 構成は、左ラベル、中央の音価表示、および右の参照表示の3要素を横1行で並べる
- 左側にはラベル`Note Duration Reference`を表示する
- 中央には音価表示`1/16`を表示する
- 中央の`1/16`は、UI-3第9単位で音価選択ComboBoxへ置き換わる静的外観として扱う
- 右側には参照表示`120.97 ms / 124.00 BPM`を表示する
- 独立した見出し行を設けない
- 6種類の音価を縦一覧として表示しない
- UI-3第7単位では、上記3つの文字列を固定表示する
- 音価、ms値、およびBPMは外観確認用の固定仮表示であり、ユーザー操作、ホスト情報、または実計算によって変更しない

#### 背景、枠、および区切り

- パネル背景は`Palette::wholeBackground`とし、実際の色は`#242628`とする
- 外周枠を描画しない
- 音価表示に独立した枠または入力欄風の背景を描画しない
- ms／BPM表示欄に枠または入力欄風の背景を描画しない
- 行または列の区切り線を描画しない
- Slider TextBoxのような編集可能な入力欄に見せない
- 中央の音価表示はUI-3第9単位でComboBoxへ置き換わる領域だが、UI-3第7単位および第8単位では操作可能な入力欄として扱わない
- メインパネルと異なる背景色、および各内容領域の確定boundsから生じる余白だけで独立領域として見せる
- 影、グロー、およびアニメーションを追加しない

#### 色、フォント、および文字揃え

| 表示要素 | 文字列 | 文字色 | フォント高 | ウェイト／スタイル | 文字揃え |
| --- | --- | --- | --- | --- | --- |
| 左ラベル | `Note Duration Reference` | `Palette::secondaryText`（`#A6ABB1`） | `15.0 logical px` | Regular／plain | 左揃え |
| 音価表示 | `1/16` | `Palette::primaryText`（`#ECEDEF`） | `16.0 logical px` | Regular／plain | 中央揃え |
| 参照表示 | `120.97 ms / 124.00 BPM` | `Palette::primaryText`（`#ECEDEF`） | `15.0 logical px` | Regular／plain | 左揃え |

- 3要素ともJUCE既定のサンセリフ系システムフォントを使用する
- 特定のフォント名を指定しない
- 外部フォントファイルを追加または同梱しない
- Bold、Italic、Condensedなどの追加スタイルを使用しない

#### 960×540基準の静的レイアウト

以下を960×540におけるlogical coordinatesの正式値とする。

| 領域 | bounds |
| --- | --- |
| Note Duration Reference背景 | `x = 24, y = 449, width = 912, height = 67` |
| 左ラベル | `x = 272, y = 468, width = 210, height = 28` |
| 音価表示 | `x = 520, y = 464, width = 129, height = 36` |
| 参照表示 | `x = 665, y = 468, width = 200, height = 28` |

- Note Duration Reference背景は、メインパネル最下部を左端から右端まで横断する帯として扱う
- 左ラベル、音価表示、および参照表示は、背景領域内で縦方向中央に揃える
- 3つの内容領域の中心は、いずれも`y = 482 logical px`とする
- 左ラベル領域と音価表示領域の間隔は`38 logical px`とする
- 音価表示領域と参照表示領域の間隔は`16 logical px`とする
- 3つの内容領域は、左ラベル、音価表示、参照表示の順に横1列で並べる

既存の縦区切り線`x = 256`および`x = 560`は、Note Duration Reference背景領域と重なる範囲では表示しない。最終描画結果では、基礎面の2本の縦区切り線を描いた後、Note Duration Reference背景を描いて重複部分を覆う。既存の縦区切り線の座標、色、および線幅自体は変更しない。

Note Duration Reference背景は既存の子Componentより後ろへ配置する。Open Time／Lockout Time縦列の6要素はDraft 0.16で確定した現行boundsを維持し、Draft 0.17では、Threshold一式、OPENインジケーター、Trigger Mode一式、およびDry/Wet一式を後述のboundsへ変更する。Note Duration Referenceの左ラベル、音価表示、および参照表示は同背景より前へ表示し、bounds、表示内容、および操作を変更しない。Note Duration Reference専用の外周枠は描画しないが、メインパネルの既存外枠は同背景より前へ表示し、従来どおり維持する。

#### Open Time／Lockout Time縦列の上方移動

UI-3第7単位では、Note Duration Referenceの横1行構成と全座標を維持したまま、同帯との干渉を解消するため、Open Time／Lockout Time縦列の以下6要素を従来位置から正確に`20 logical px`上方へ移動する。

| 要素 | 変更前bounds | UI-3第7単位の変更後bounds |
| --- | --- | --- |
| Open Time値表示欄 | `x = 604, y = 115, width = 113, height = 30` | `x = 604, y = 95, width = 113, height = 30` |
| Open Timeロータリーノブ | `x = 611, y = 152, width = 100, height = 100` | `x = 611, y = 132, width = 100, height = 100` |
| Open Timeラベル | `x = 594, y = 258, width = 134, height = 24` | `x = 594, y = 238, width = 134, height = 24` |
| Lockout Time値表示欄 | `x = 605, y = 292, width = 113, height = 30` | `x = 605, y = 272, width = 113, height = 30` |
| Lockout Timeロータリーノブ | `x = 611, y = 328, width = 100, height = 100` | `x = 611, y = 308, width = 100, height = 100` |
| Lockout Timeラベル | `x = 583, y = 438, width = 156, height = 24` | `x = 583, y = 418, width = 156, height = 24` |

- 6要素とも`x`、`width`、`height`を変更せず、`y`だけを変更前から`20 logical px`減らす
- ロータリーノブの外形boundsは、第16節および上表の整数logical coordinatesを正式値とし、本単位では水平方向の座標を変更しない
- Open Time値表示欄と同ノブの間隔`7 logical px`、同ノブと同ラベルの間隔`6 logical px`を維持する
- Open TimeラベルとLockout Time値表示欄の間隔`10 logical px`を維持する
- Lockout Time値表示欄と同ノブの間隔`6 logical px`、同ノブと同ラベルの間隔`10 logical px`を維持する
- 変更後のLockout Timeラベル下端は`y = 442`、Note Duration Reference背景上端は`y = 449`であり、両者の間に正確に`7 logical px`の空きを設ける
- Open Time値表示欄の上端は`y = 95`であり、メインパネル上端`y = 24`との間に`71 logical px`の空きを維持する
- 変更後の6要素は、Threshold一式、Dry/Wet一式、OPENインジケーター、Trigger Mode一式、Note Duration Reference背景および同帯内の3要素と幾何学的に重ならない
- 変更後の6要素は、すべてメインパネルのbounds内へ収める
- Open Time／Lockout Time縦列はDraft 0.16の現行boundsを維持し、Draft 0.17では追加移動しない

#### 残る主要UI要素の上方移動

Draft 0.17では、Note Duration Referenceより上にある主要UI全体を同じ垂直基準へそろえるため、Draft 0.16で移動していなかった以下9要素を現在位置から正確に`20 logical px`上方へ移動する。

| 要素 | Draft 0.16の変更前bounds | Draft 0.17の変更後bounds |
| --- | --- | --- |
| Threshold値表示欄 | `x = 95, y = 222, width = 113, height = 30` | `x = 95, y = 202, width = 113, height = 30` |
| Thresholdロータリーノブ | `x = 100, y = 260, width = 100, height = 100` | `x = 100, y = 240, width = 100, height = 100` |
| Thresholdラベル | `x = 76, y = 369, width = 150, height = 24` | `x = 76, y = 349, width = 150, height = 24` |
| OPENインジケーター | `x = 301, y = 119, width = 208, height = 208` | `x = 301, y = 99, width = 208, height = 208` |
| Trigger Mode ComboBox | `x = 305, y = 376, width = 199, height = 29` | `x = 305, y = 356, width = 199, height = 29` |
| Trigger Modeラベル | `x = 305, y = 418, width = 199, height = 24` | `x = 305, y = 398, width = 199, height = 24` |
| Dry/Wet値表示欄 | `x = 783, y = 219, width = 113, height = 30` | `x = 783, y = 199, width = 113, height = 30` |
| Dry/Wetロータリーノブ | `x = 788, y = 262, width = 100, height = 100` | `x = 788, y = 242, width = 100, height = 100` |
| Dry/Wetラベル | `x = 773, y = 369, width = 130, height = 24` | `x = 773, y = 349, width = 130, height = 24` |

- 9要素とも`x`、`width`、`height`を変更せず、`y`だけをDraft 0.16の位置から`20 logical px`減らす
- Threshold一式、Trigger Mode一式、およびDry/Wet一式は、それぞれのグループ内部の並び順、要素間の距離、および視覚的なまとまりを維持する
- OPENインジケーターはComponent全体を移動し、同Componentのローカルbounds全体へ描く背景と枠も一体で同じ`20 logical px`上方へ移動する
- 変更後のOPENインジケーター上端は`y = 99`であり、メインパネル上端`y = 24`との間に`75 logical px`の空きがある
- 変更後のOPENインジケーター下端は`y = 307`、Trigger Mode ComboBox上端は`y = 356`であり、両者の間に`49 logical px`の空きがある
- 変更後のTrigger Modeラベル下端は`y = 422`、Note Duration Reference背景上端は`y = 449`であり、両者の間に`27 logical px`の空きがある
- 変更後のDry/Wetラベル下端は`y = 373`、Note Duration Reference背景上端は`y = 449`であり、両者の間に`76 logical px`の空きがある
- 変更後のThreshold一式、OPENインジケーター、Trigger Mode一式、およびDry/Wet一式は、互いに、Open Time／Lockout Time縦列と、Note Duration Reference背景および同帯内の3要素と幾何学的に重ならない
- 変更後の9要素は、すべてメインパネルのbounds`x = 24, y = 24, width = 912, height = 492`内へ収める
- Open Time／Lockout Time縦列、Note Duration Reference帯と同帯内の3要素、メインパネル、外周、既存の縦区切り線、およびその他すべての既存UI座標は変更しない
- Lockout Timeラベル下端`y = 442`とNote Duration Reference背景上端`y = 449`の`7 logical px`の空きを維持する
- 機能、DSP、AudioProcessorValueTreeState、および動的なNote Duration Reference処理は変更しない

#### リサイズ

- 960×540を基準論理サイズとする
- 640×360を含むすべての許可サイズで、UI全体と同じ共通`scale`を使用して一様に拡大・縮小する
- 640×360専用のレスポンシブ・リフローを行わない
- 文字だけを別の倍率で拡大・縮小しない
- bounds、内側余白、要素間隔、およびフォント高へ同じ共通`scale`を適用する
- 960×540と640×360で、左ラベル、音価表示、および参照表示を横1行に並べる同じ構成を維持する

#### 明示的な非対象

UI-3第7単位では、以下を実装または変更しない。

- DAWからのBPM取得
- `processBlock()`でのBPM取得
- `AudioPlayHead`または`PositionInfo`の使用
- BPM共有用`atomic`
- 500 ms周期の`Timer`
- BPM変更の動的反映
- 音価からmsへの実計算
- BPM取得不能時の動的な表示切り替え
- 音価選択の操作
- Note Duration Reference用ComboBoxまたはPopupMenuの実動作
- Open TimeまたはLockout Timeとの連動
- OPENインジケーターの動的連動
- 開発者向けパネル
- DSP変更
- AudioProcessorValueTreeStateの変更
- DAW Automationまたは状態保存
- CMake変更
- JUCEまたはJUCE submoduleの変更

第18節で確定済みのホストBPM取得、固定`1/16`のms換算式、500 ms更新、Processorのatomicへ共有されたBPM変更への追従、およびBPM取得不能時の`--.-- ms / ---.-- BPM`表示は削除しない。これらはUI-3第7単位へ含めず、UI-3第8単位で使用する。音価選択ComboBoxおよびPopupMenuはUI-3第9単位で使用する。

#### 2026-08-07 Ableton Live受入れ結果

Draft 0.17に基づくWindows x64 Release VST3について、ユーザーがAbleton Live上でUI-3第7単位の外観、レイアウト、および既存操作を手動確認した。CodexによるAbleton Liveの起動、画面操作、およびスクリーンショット確認は行わず、以下はユーザーから報告された受入れ結果を正式に記録する。

確認環境は以下のとおりとする。

- 基準サイズ`960 × 540`
- 最小サイズ`640 × 360`
- Windows x64 Release VST3
- Ableton Live
- テスト配置先`S:\VST3\SpinnageFactory`

`960 × 540`の受入れ結果は以下のとおりとする。

- Note Duration Referenceが通常UI下部の横1行構成で正常に表示される
- 左ラベル`Note Duration Reference`、中央の`1/16`、および右の`120.97 ms / 124.00 BPM`が欠けや重なりなく表示される
- Note Duration Referenceより上にある主要UI全体を`20 logical px`上方へ移動した配置が自然に見える
- Open Time／Lockout Time縦列との視覚的なバランスに問題がない
- Lockout TimeラベルとNote Duration Reference帯の間隔に問題がない
- Note Duration Reference帯内に既存の縦区切り線が表示されない
- メインパネルの既存外周線が維持される
- その他の既存UIに外観上の回帰がない

`640 × 360`の受入れ結果は以下のとおりとする。

- `960 × 540`と同じ構成を維持したまま、UI全体が一様に縮小される
- Note Duration Referenceの3要素に欠けや重なりがない
- 文字を判読できる
- Lockout TimeラベルとNote Duration Reference帯が重ならない
- 外周線、縦区切り線、および背景描画に崩れがない
- その他の既存UIに外観上の回帰がない

操作の受入れ結果は以下のとおりとする。

- Thresholdを操作できる
- Open Timeを操作できる
- Lockout Timeを操作できる
- Dry/Wetを操作できる
- Trigger ModeのPopupMenuを操作できる
- SHOT／RETRIGを正常に切り替えられる
- AudioProcessorValueTreeState（APVTS）の各Attachmentおよび各コントロールの既存操作に回帰がない

以上の外観、レイアウト、および操作の確認項目はすべて合格とする。DAWからのBPM取得、固定`1/16`のms実計算、Timer、および動的参照表示はUI-3第8単位で扱い、音価選択動作はUI-3第9単位で扱う。OPENインジケーターの動的連動はUI-3第10単位で扱う。UI-3第7単位「Note Duration Referenceの静的外観とレイアウト」は正式完了とする。

## 20. 開発者用パネル

開発者用パネルは、調整終了後に完全削除する機能ではない。

最終版のソースコードにも残す、開発・保守用の内部機能として定義する。

- 別ウィンドウではなく、通常UIの右側へ拡張表示する
- `IsDebug = 0`の場合は非表示
- `IsDebug = 1`の場合は表示
- 開発者用パネル表示時は、プラグインウィンドウの横幅を広げる
- UI-3第11単位では、`PluginEditor.cpp`の匿名namespace内にfile-localな`constexpr bool isDebug = false`を定義する
- IsDebugは0または1で扱う
- IsDebug変更後は再ビルドする
- 通常UIへIsDebug切り替えボタンを置かない
- IsDebugはAudioProcessorValueTreeStateへ登録しない
- IsDebugをDAWオートメーション対象にしない
- IsDebugをDAWプロジェクト保存対象にしない
- IsDebugをProcessorへ持たせない
- IsDebugをCMakeビルドフラグにしない
- IsDebugを`_DEBUG`または`JUCE_DEBUG`へ連動させない
- 一般ユーザーが通常操作で開発者用パネルを表示できないようにする

### UI-3第11単位のDeveloperPanel基盤

UI-3第11単位の目的は、将来のThreshold／Time操作マッピング調整機能を載せるための、内部開発専用パネルの表示・リサイズ基盤を作ることである。本単位では調整機能そのものを実装しない。

DeveloperPanelは次の構造とする。

- `TimeGateAudioProcessorEditor`内のprivate nested classとして、`juce::Component`を継承する小さな専用Componentを定義する
- Editorが値メンバーとして所有し、新規ソースファイルおよび動的確保を追加しない
- `isDebug == false`では表示せず、通常UIのComponent構成およびboundsを変更しない
- `isDebug == true`では第16節のDeveloperPanel領域へ表示する
- 将来、Mapping入力、Apply、Reset、およびCopy Settingsを同Componentへ追加できる所有境界とする
- 本単位では背景色`#2E3134`と枠色`#565B61`による背景および枠だけを描画する
- 枠幅は`1.0 logical px`、パネルboundsの内側描画、角丸なしとし、第19節の既存メインパネル外枠仕様を再利用する
- UI-3カラーパレットへ新しい色を追加せず、既存のPalette定義を使用する
- 本単位では見出し、ラベル、ボタン、Slider、入力欄、またはその他の仮Componentを追加しない
- パネル内部余白および将来の項目配置は後工程で決定する

UI-3第11単位では、以下を実装または変更しない。

- Threshold Mapping、Open Time Mapping、およびLockout Time Mappingの調整
- 独自ノブ操作マッピング
- Apply、Reset、およびCopy Settings
- パネル内の数値入力
- Mappingの境界値、配分、およびカーブの決定
- AudioProcessorValueTreeStateのrange、skew、interval、正規化マッピング、またはパラメータ構造
- DAW AutomationおよびPlugin state
- Processor、DSP、Attack、Release、およびFade
- OPENインジケーター、Note Duration Reference、および既存Timer

UI-3第11単位より後の工程では、開発者用パネルで以下を調整できるようにする。

Draft 0.5で確定したAPVTSの`NormalisableRange`と正規化マッピングは固定する。以下のThreshold UI MappingとTime UI Mappingは、将来実装する通常UI固有の操作マッピングだけを指し、APVTSの正規化マッピングを変更しない。

### Threshold UI Mapping:

将来の通常UIにおけるThresholdノブの操作感は非線形とする。これはAPVTSの正規化マッピングとは別のUI操作仕様である。

- -10.00～0.00 dBに最も広いノブ操作範囲を割り当てる
- -30.00～-10.00 dBは標準的な感度とする
- -60.00～-30.00 dBは比較的短い操作距離で移動できるようにする
- dB自体が対数表現であることと、通常UIの操作マッピングは別の問題として扱う
- 純粋な対数関数へ固定しない
- 滑らかな区分マッピングを第一候補とする
- 区分境界で操作感に段差が出ないようにする
- 直接数値入力はThreshold UI Mappingに影響されない

開発者用パネルでは以下を調整する。

- 区分境界
- 各dB領域へ割り当てるノブ可動域の比率
- 境界部分の補間方法または滑らかさ

以下は初期候補であり、確定値ではない。

- -60～-30 dB: ノブ可動域の約25%
- -30～-10 dB: ノブ可動域の約35%
- -10～0 dB: ノブ可動域の約40%

### Time UI Mapping:

将来の通常UIでは、ノブ位置から時間値への操作マッピングを単純なリニアにしない。これはAPVTSの正規化マッピングとは別のUI操作仕様である。

- アタック抽出で重要になる10～100 ms付近を細かく操作できること
- 10 ms、20 ms、30 ms、50 msなどを実用的な操作距離で設定できること
- 数百msから4秒までの長い時間も設定できること
- Open TimeとLockout Timeには原則として同じTime UI Mappingを使用する
- 直接数値入力はTime UI Mappingに影響されない

開発者用パネルでは以下を調整する。

- Open TimeとLockout Timeに使用する非線形マッピング
- 短時間領域の境界
- 中時間領域の境界
- 各時間領域へ割り当てるノブ可動域
- skew値またはカーブ指数を採用する場合はその値

開発者用パネルには以下の操作を配置する。

- Apply
- Reset
- Copy Settings

Applyの仕様:

- 入力した調整値を現在の通常UIのノブ操作マッピングへ反映する
- 再ビルドせず、プラグインを使用しながら操作感を試せること
- 音声処理を停止させるロックや待機を使用しない
- 不正な調整値は拒否するか安全な範囲へ制限する

Resetの仕様:

- 開発初期候補の設定値へ戻す
- Thresholdの初期候補は25% / 35% / 40%の配分を含む
- Reset後もApply操作によって反映する設計としてよい

Copy Settingsの仕様:

- 現在の全調整値をプレーンテキストとしてクリップボードへコピーする
- 小数点にはピリオドを使用する
- 項目名が安定した機械的に読みやすい形式とする
- Threshold UI MappingとTime UI Mappingの全値を含める
- コピーしたテキストをChatGPTへ貼り、最終値を仕様書および固定コードへ正確に転記できること
- スクリーンショットがなくても、Copy Settingsの結果だけで全調整値を確認できること

開発者用パネルの調整値について、以下を明記する。

- 通常のプラグインパラメータにはしない
- DAWオートメーション一覧へ表示しない
- 通常ユーザーの保存状態を汚さない
- パラメータIDを変更しない
- ホストから見えるパラメータ範囲を変更しない
- APVTSの`NormalisableRange`、interval、正規化マッピングを変更しない
- 開発中に調整するのは、主として通常UIのノブ位置・操作距離と実値の対応である
- 登録済みAudioProcessorValueTreeStateのパラメータ構造を動的に作り直さない
- マッピング確定後も、IsDebugを1にすれば再調整可能とする

開発者用パネルの将来の調整項目、内部余白、および項目配置は後工程で確定する。UI-3第11単位のDeveloperPanel論理サイズ、配置、表示条件、背景、および枠は本節と第16節の値を正式仕様とする。

## 21. ライセンスと配布方針

- Time GateはBOOTHでの販売を前提としない
- 将来配布する場合は、ソースコード公開を伴うオープンソース形式を基本とする
- プロジェクト本体のライセンスはGNU Affero General Public License version 3 or laterとする
- SPDX識別子はAGPL-3.0-or-laterとする
- LICENSEファイルは今回の作業では作成しない
- LICENSEファイルは別工程で追加する
- 使用するJUCEバージョンのライセンス条件との適合性は、実際の配布前に公式ライセンス文書で再確認する

現在の未決事項から、以下を削除する。

- プロジェクト本体のライセンス

JUCEの利用条件については、配布前の再確認事項として残す。

## 22. 対象OSと配布方法

- 初期版はWindows x64のVST3だけを対象とする
- 初期版ではmacOS版を作成しない
- AUを作成しない
- Universal Binaryを作成しない
- Appleコード署名を行わない
- Notarizationを行わない
- macOS対応はWindows版完成後の遠い将来の検討事項とする
- 初期版ではWindowsインストーラーを作成しない
- 開発中および初期配布では、VST3パッケージを手動配置する
- ローカルVST3テストの標準配置先は`S:\VST3\SpinnageFactory`とする
- Releaseビルド済みの`Time Gate.vst3`をAbleton Liveで受入れ試験する際は、この標準配置先を使用する
- 将来インストーラーを作成する場合は、インストール先をユーザーが選択できるようにする

## 23. 受け入れ条件

初期版について、最低限以下を確認する。

- Ableton LiveがVST3として認識する
- ホストへ公開するプラグインパラメータは指定された5つだけである
- 通常UIには、その5つのプラグインパラメータを操作するコントロールを配置する
- ゲート状態インジケーター、音価参照表示、IsDebug時の開発者用パネルは非パラメータ要素として許可する
- IsDebug = 0の通常ユーザー画面には開発者用パネルを表示しない
- 各パラメータの範囲と初期値が仕様通り
- SHOTの再アーム条件が仕様通り
- RETRIGのLOCKOUT終了判定が仕様通り
- ARMEDとLOCKOUTのWet出力がデジタルゼロ
- Dry/Wetが単純加算ではなくリニアクロスフェード
- 2 msフェードがOpen Timeに含まれる
- `N < 2 × fixedFadeSamples`の場合、整数除算によってFade InとFade Outを重複なく配分する
- 0秒のOpen TimeとLockout Timeでクラッシュ、無限ループ、停止が起きない
- processBlock内でリアルタイム非安全な処理を行わない
- Thresholdが常に小数点以下2桁で表示される
- 0.01 dB精度で直接入力できる
- 入力値が表示上で小数点以下1桁へ丸められない
- `-17.35`と`-17.35 dB`の両方を入力できる
- 4つのSlider内TextBoxが編集可能で、Returnとフォーカス喪失では確定し、Escapeでは取り消す
- 前後空白、許可された数値文法、単位の有無を全文一致で判定する
- 不正な文字列、NaN、正負の無限大を拒否し、Slider、AudioProcessorValueTreeState、DAWホストの値を変更しない
- 不正入力後は、DAWオートメーションやLive Set復元を反映した現在の有効なSlider値を再表示する
- 文法的に正常な範囲外値は既存の`NormalisableRange`によって範囲制限とintervalへのスナップを受ける
- Dry/Wetのintervalが1.0 %で、0～100の整数パーセント単位で動作する
- Dry/Wetは小数点以下を表示せず、`0 %`、`25 %`、`50 %`、`100 %`の形式で表示する
- Dry/Wetではパラメータ固有の整数入力文法が共通数値文法に優先する
- Dry/Wetで`50`、`50%`、`50 %`は`50 %`、`+25`は`25 %`として正常に反映する
- Dry/Wetで文法的に正常な範囲外整数`-1`は`0 %`、`150`は`100 %`へ制限する
- Dry/Wetで`50.0`、`50.5 %`、`abc`、`NaN`、`Infinity`を不正入力として拒否し、現在の有効値を変更しない
- Dry/WetのSlider操作、正常なTextBox直接入力、Ableton Live側操作、オートメーション、Live Set保存・復元、およびUI再表示で整数パーセント単位の同期を維持する
- 0.00 dBと-60.00 dBへ正確に到達できる
- -10.00～0.00 dB付近を細かくノブ操作できる
- 区分境界で操作感の明確な段差がない
- 直接入力はノブマッピングに影響されない
- 持続する低音がThreshold以上でも、波形の各周期を別々のアタックとして誤検出しない
- 明確に分離した16分音符のシンセベースでは、各ノートのアタックを個別に検出できる
- Threshold付近の微小な揺れで連続トリガーしない
- AttackとReleaseが指定式の1次IIR係数で計算され、0.10 msと30.00 msを約63.2%到達の時定数として扱う
- 再アーム判定をトリガー判定より先に行い、1サンプルのトリガーイベントが最大1回である
- OPEN中および有効なLOCKOUT期間中のトリガーイベントを次の周期へ保存・予約しない
- Dry/Wet 100%で、指定したOpen Time分のアタック断片を抽出できる
- SHOTと長いLockout Timeを組み合わせ、一定区間内の最初のアタックだけを抽出できる
- 長いLockout Timeによる抽出が、ホスト小節頭への強制同期ではないことを確認できる
- 10～100 ms付近を無理なく調整できる
- Open Timeを直接入力できる
- Lockout Timeを直接入力できる
- 0秒と4秒へ正確に到達できる
- 1秒未満はms、1秒以上はsで表示される
- msとsの表示切り替えが、表示用に丸める前の実際の保存値で判定される
- Open TimeとLockout Timeの値表示は小数点以下2桁である
- 時間の単位なし入力では、解析後の数値が5未満なら秒、5以上ならミリ秒として解釈する
- 単位なしの`4.00`、`4.01`、`4.10`は秒として解釈し、4秒を超えた値は`4.00 s`へ制限する
- 単位なしの`5`、`5.00`は`5.00 ms`、`250`、`250.00`は`250.00 ms`として解釈する
- 単位付き入力では指定単位を優先し、単位解釈と秒への変換後に既存の0～4秒の範囲制限と0.10 ms刻みへのスナップを適用する
- `4.01 ms`は`4.00 ms`へスナップされ、`4.10 ms`は正確に到達できる
- 正常なTextBox入力、Slider操作、Ableton Live側操作、オートメーション、Live Set保存・復元、およびUI再表示で双方向同期を維持する
- Fade InとFade Outが固定値2.00 msのリニアフェードとして動作する
- 短いOPENが奇数サンプルの場合、Fade In側へ1サンプル多く割り当てられ、フェードが重複しない
- Open Timeが0秒でもクラッシュや無限ループが起きない
- Open Timeが1サンプルの場合、その1サンプルのゲートゲインが1.0になる
- Open Timeが2サンプルの場合、ゲートゲインが順に1.0、0.0になる
- RETRIG、Open Time 0秒、Lockout Time 0秒、入力がThreshold以上の場合も、1サンプル内で無限に状態遷移しない
- LOCKOUTの残りが0になったサンプルでは終了判定せず、次のサンプル冒頭で1回だけ判定する
- 状態カウンターを0から減算せず、負数にしない
- Open Time、Lockout Time、固定フェード時間が`std::llround`相当で最も近い整数サンプルへ変換される
- OPEN途中のOpen Time変更は次のOPENから反映される
- LOCKOUT途中のLockout Time変更は次のLOCKOUTから反映される
- Dry/Wet変更に5.00 msのリニア平滑化が適用される
- `prepareToPlay()`直後は現在のDry/Wet値から開始し、0からの不要なランプを行わない
- Dry/Wetランプ途中の変更では、その時点の現在値から新しい5.00 msランプを開始する
- sample rate変更に伴う`prepareToPlay()`で一時的DSP状態がARMEDへ初期化される
- 停止、再開、シーク、ループジャンプだけを理由に状態がリセットされない
- UI-3第10単位では、OPEN中に中央インジケーターが`#FFAD56`で点灯し、輝度ブーストおよびグローがない
- UI-3第10単位では、DSP上のOPENが短くてもUIの点灯表示が`100 ms`以上保持される
- UI-3第10単位の表示保持がDSPのゲート時間、状態遷移、および音声出力へ影響しない
- ARMED中は暗く表示される
- LOCKOUT中も暗く表示される
- Trigger ModeをプルダウンでSHOTまたはRETRIGへ変更できる
- PNGやJPEGなどの画像素材を使っていない
- 5つのプラグインパラメータ以外の通常ユーザー向けパラメータを追加していない
- UI-3第7単位では、最下段の帯状領域に左ラベル`Note Duration Reference`、中央の`1/16`、および右の`120.97 ms / 124.00 BPM`が横1行で固定表示される
- UI-3第7単位では、中央の`1/16`がUI-3第9単位の音価選択ComboBoxへ置き換わる静的外観として表示され、操作できない
- UI-3第7単位では、Note Duration Referenceの外周、音価表示、参照表示、および行・列に枠または区切り線が表示されない
- UI-3第7単位では、BPM取得、音価からmsへの実計算、音価選択操作、および動的更新が行われない
- UI-3第7単位では、Open Time／Lockout Time縦列の6要素がDraft 0.16でそれぞれ変更前から`20 logical px`上方へ移動し、Draft 0.17ではその位置から追加移動しない
- Draft 0.17では、Threshold一式、OPENインジケーター、Trigger Mode一式、およびDry/Wet一式の9要素がDraft 0.16の位置から`20 logical px`上方へ移動し、各要素の`x`、`width`、`height`および各グループ内部の間隔が維持される
- 変更後のLockout TimeラベルとNote Duration Reference背景の間に`7 logical px`の空きがあり、両者が重ならない
- Note Duration Referenceの横1行構成、文字列、および全座標、ならびにメインパネル、外周、および既存の縦区切り線の座標が変更されていない
- UI-3第7単位のNote Duration Referenceが、960×540と640×360で3要素の横1行構成を維持する

### UI-3第8単位の受入れ条件（完了済み）

- 固定`1/16`、124 BPMの場合、`120.97 ms / 124.00 BPM`と表示される
- 左ラベルは`Note Duration Reference`のまま維持され、すべて大文字の見出しへ変更されない
- 現在の横1行レイアウト、bounds、背景色、枠なし、区切り線なし、Regular／plain、および文字色が変化しない
- 音価`1/16`は固定表示のままであり、ComboBoxまたはPopupMenuが追加されない
- Editor生成直後にProcessorのatomicを読み、有効なBPMがあれば最初の500 ms Timerを待たずに換算表示される
- Editor生成直後にBPMが未取得または無効なら、`--.-- ms / ---.-- BPM`が最初の500 ms Timerを待たずに表示される
- Editorの構築完了後に、UI-3第7単位の静的テスト文字列`120.97 ms / 124.00 BPM`が古い値として残らない
- Editor生成直後の即時更新後は、500 ms周期でProcessorのatomicへ共有されたBPM変更へ追従する
- BPM取得不能、BPMが0以下、NaN、または無限大の場合に、ゼロ除算、クラッシュ、または非有限値の表示が起きない
- 再生中と停止中のどちらでも、`processBlock()`が呼ばれ、ホストから有効なBPMが提供される限り、その値を表示と換算へ使用する
- Ableton Liveの停止中に`processBlock()`が継続し、有効なBPMが提供される場合、次の500 ms更新周期で表示と換算がLive本体の現在テンポへ追従する
- 停止中に`processBlock()`が呼ばれない場合は最後に共有されたBPMまたはquiet NaNを保持し、Message Thread側のタイムアウトで表示を変更しない
- `processBlock()`再開時にBPMが取得不能または無効ならquiet NaNへ更新され、次のUI更新で`--.-- ms / ---.-- BPM`を表示する
- Editorを閉じるとTimerが停止し、再度開いたときはProcessorが保持する最新状態を直ちに表示する
- BPM共有値、換算値、および固定音価をAPVTS、DAW Automation、または状態保存へ追加しない
- 既存のゲートDSP、状態機械、ゲート時間、および音声出力が変化しない

#### 2026-08-07 Windows x64 Release／Ableton Live受入れ結果

Draft 0.19に基づくUI-3第8単位「BPM取得と固定1/16 Note Duration Referenceの動的表示」について、Windows x64 ReleaseビルドとユーザーによるAbleton Live上の手動受入れを実施した。CodexはAbleton Liveを起動または操作していない。

- Windows x64 Releaseビルドが成功した
- 最終ビルド結果は警告0、エラー0だった
- Ableton Liveのテンポが`124.00 BPM`のとき、固定`1/16`の参照表示が`120.97 ms / 124.00 BPM`となった
- Ableton Liveのテンポを`100.00 BPM`へ変更すると、参照表示が`150.00 ms / 100.00 BPM`へ正常に追従した
- 500 ms周期の更新速度でテンポ変更を十分に追従でき、Note Duration Referenceの参照表示としてこの周期を正式採用した
- プラグインUIを閉じて再表示すると、Processorが保持する最新BPMが最初のTimer callbackを待たず直ちに表示された
- UI再表示後に、古い`124.00 BPM`表示またはUI-3第7単位の静的テスト値が残らなかった
- 左ラベル`Note Duration Reference`、中央の固定`1/16`、横1行レイアウト、bounds、背景、枠、区切り線、フォント、および文字色に回帰がなかった
- 既存ノブ、Slider TextBox、Trigger Mode、および静的なOPENインジケーターに外観上の回帰がなかった
- BPM共有値および参照表示はAPVTS、DAW Automation、および状態保存の対象外のままだった
- ゲートDSP、状態機械、ゲート時間、および音声出力に動作変更がなかった
- CMakeおよびJUCEに変更がなかった

本受入れ時点では`640 × 360`表示を確認していなかったため、UI-3第8単位について同サイズを受入れ済みとは記録しなかった。その後、UI-3第9単位のAbleton Live最終受入れで`640 × 360`におけるBPM動的表示を含むNDR全体を確認し、この未確認項目は確認済みとなった。

以上の確認項目はすべて合格とし、UI-3第8単位「BPM取得と固定1/16 Note Duration Referenceの動的表示」は正式完了とする。次工程はUI-3第9単位「音価選択ComboBox／PopupMenuと6音価の切り替え」とする。

### UI-3第9単位の受入れ条件（完了済み）

- 中央の固定音価領域が通常のComboBox／PopupMenuによるプルダウンへ置き換わる
- 特殊な独自選択Componentまたは新規LookAndFeelクラスを使用せず、既存`TimeGateLookAndFeel`によってTrigger Mode ComboBox／PopupMenuと同じ箱型外観になる
- NDRだけのための新色が追加されていない
- 音価選択ComboBoxのboundsが`520, 464, 129, 36`であり、既存の横1行レイアウトが維持される
- Trigger Mode ComboBoxのboundsが`305, 353, 199, 36`であり、x座標と従来幅`199 logical px`を維持したままNDR音価選択ComboBoxと高さ`36 logical px`へ統一される
- 両ComboBoxのPopupMenu項目高に専用の抑制または個別の固定処理がなく、既存JUCE／LookAndFeelの標準挙動を使用する
- 選択肢が`1`、`1/2`、`1/4`、`1/8`、`1/12`、`1/16`の6音価だけである
- 初期選択が`1/16`である
- 換算時間と参照BPMは読み取り専用で、音価選択ComboBoxだけがパネル内で操作可能である
- `1`、`1/2`、`1/4`、`1/8`、`1/12`、`1/16`が、それぞれ`240000.0 / BPM`、`120000.0 / BPM`、`60000.0 / BPM`、`30000.0 / BPM`、`20000.0 / BPM`、`15000.0 / BPM`で換算される
- 音価変更直後に、次の500 ms Timer callbackを待たず、表示用に丸める前のBPMから正しい値へ更新される
- 500 ms Timerが、音価変更後もBPM追従用として継続する
- BPM取得不能中に音価を変更しても`--.-- ms / ---.-- BPM`を維持し、BPM再取得後はその時点で選択中の音価を使って再計算される
- 音価選択がEditorローカル状態だけで保持され、新しいEditor生成時だけ`1/16`へ初期化される
- 同一Editorインスタンスのhide／showでは、その時点の選択が維持される
- 音価選択がOpen Timeを変更しない
- 音価選択がLockout Timeを変更しない
- 音価選択がAPVTS、DAW Automation、および状態保存の対象にならない
- 音価選択がテンポ同期モードとして扱われない

#### 2026-08-07 Windows x64 Release／Ableton Live最終受入れ結果

高さ統一後のUI-3第9単位「音価選択ComboBox／PopupMenuと6音価の切り替え」について、Windows x64 Release再ビルド、VST3再配置、およびユーザーによるAbleton Live上の手動受入れを実施した。Codexは本最終受入れでAbleton Liveを起動または操作していない。

実装・機能受入れ結果は以下のとおりとする。

- NDR中央の静的`1/16` LabelがJUCEの通常のComboBoxへ置き換わった
- 音価選択肢は`1`、`1/2`、`1/4`、`1/8`、`1/12`、`1/16`の6項目だけであり、この順序で表示された
- 新規Editor生成時の初期選択が`1/16`だった
- PopupMenuの項目順が仕様どおりだった
- 現在選択中の項目へtickが表示された
- hover／highlight表示が正常だった
- Trigger Mode ComboBox／PopupMenuと同じ箱型の既存`TimeGateLookAndFeel`で表示された
- 音価変更直後に500 ms Timerの次回callbackを待たず、右側表示が即時再計算された
- 6音価すべての換算結果が確定式どおりだった
- `1/12`を含め、各音価の換算が正常だった
- 選択音価を維持したままAbleton LiveのBPM変更へ追従した
- BPM表示はUI-3第8単位で受入れ済みの取得、未丸め値使用、500 ms追従、および小数点以下2桁表示を維持した
- 音価選択はAPVTS、DAW Automation、およびPlugin stateの対象外だった
- 音価選択からOpen TimeまたはLockout Timeへの値の転送がなかった
- 音価選択はテンポ同期モードとして動作しなかった
- 新規Editor生成時だけ音価選択が`1/16`へ初期化された
- 同一Editorインスタンスでは、hide／showを含めて選択状態が維持された

960×540の受入れ結果は以下のとおりとする。

- ComboBoxの外観が正常だった
- PopupMenuに6項目が仕様どおり表示された
- 現在選択項目のtickが正常に表示された
- hover／highlight表示が正常だった
- PopupMenuが上方向へ正常に展開した
- PopupMenuおよび各項目に見切れがなかった
- NDRの横1行構成が維持された
- 既存UIに外観上の回帰がなかった

640×360の受入れ結果は以下のとおりとする。

- ComboBoxの文字、枠、およびシェブロンが正常に表示された
- `1/12`を含む全6項目が表示された
- PopupMenuに見切れがなかった
- tick、hover、およびhighlight表示が正常だった
- NDRの横1行構成が維持された
- BPM動的表示が正常だった
- 既存UIに外観上の回帰がなかった

この640×360受入れにより、UI-3第8単位の受入れ時点で未確認だった同サイズの動的NDR表示も確認済みとする。

最終受入れ前の外観微調整と再検証結果は以下のとおりとする。

- Trigger Mode ComboBoxのboundsを変更前の`305, 356, 199, 29`から最終値`305, 353, 199, 36`へ変更した
- NDR音価選択ComboBoxのboundsは`520, 464, 129, 36`のまま維持した
- 両ComboBoxの高さを`36 logical px`へ統一した
- Trigger Mode ComboBoxの幅`199 logical px`とx座標`305`を維持した
- PopupMenu項目高を固定する専用処理は追加しなかった
- 高さ統一後のWindows x64 Release再ビルドは警告0、エラー0で成功した
- Release VST3を`S:\VST3\SpinnageFactory`へ再配置した
- ユーザーがAbleton Live上で高さ統一後の最終外観を確認し、合格と判定した

以上の実装・機能、960×540、640×360、および高さ統一後の最終外観に関する確認項目はすべて合格とし、UI-3第9単位「音価選択ComboBox／PopupMenuと6音価の切り替え」を正式完了とする。次工程はUI-3第10単位「OPENインジケーターの動的連動」とする。第10単位の既存実装仕様は本受入れ記録では変更しない。

### UI-3第10単位の受入れ条件（完了済み）

- OPEN中の点灯色が`#FFAD56`である
- 点灯時に輝度ブーストおよびグローがない
- DSP上のOPENが`100 ms`以上の場合は、実際のOPEN中に点灯表示される
- Editorが存在している間にDSP上で開始したOPENが`100 ms`未満の場合も、generation counterの変化を観測した時点からUI表示だけが`100 ms`以上保持される
- Open Timeが0サンプルの場合は実際のOPEN開始として数えられず、OPENインジケーターが点灯しない
- 1サンプルなどTimer周期より短いOPENでも、Editorが存在している間に開始すればgeneration counterの変化により検出できる
- 同一Timer tick間に複数のOPEN開始があった場合は、個別の点滅を再現せず1回以上の開始として100 ms保持を更新する
- 新規Editorは生成前に完了したOPENを再表示せず、生成時点でDSPが現在OPEN中の場合は直ちに点灯して生成時点から最低100 ms保持する
- OPEN終了時およびDSP state reset時に現在OPENの共有値が`false`となり、OPEN開始counterはProcessorの寿命中に0へ戻らない
- 単一Timerが約60 Hzで動作し、OPEN表示は毎tick確認される一方、Note Duration Referenceの周期更新は経過時間500 msごとに維持される
- 音価変更直後はNote Duration Referenceが即時再計算され、その時点から次の500 ms周期を数える
- UI表示保持がDSP上のOPEN時間、状態遷移、ゲート用エンベロープ、および音声出力へ影響しない
- OPENインジケーターの基準boundsが`301, 99, 208, 208`から変更されていない
- 点灯状態が変化した場合だけOPENインジケーター自身が再描画され、TimerごとにEditor全体を再描画しない
- OPEN表示をAPVTS、DAW Automation、および状態保存へ追加しない

#### 2026-08-07 Windows x64 Release／Ableton Live受入れ結果

Draft 0.22に基づくUI-3第10単位「OPENインジケーターの動的連動」について、Windows x64 Releaseビルド、VST3テスト配置、およびユーザーによるAbleton Live上の手動受入れを実施した。CodexはAbleton Liveを起動または操作していない。

- Windows x64 Releaseビルドは警告0、エラー0で成功した
- Release VST3を`S:\VST3\SpinnageFactory`へテスト配置した
- Open Timeを約500 msとした通常OPENでは、DSPのOPEN中に中央インジケーターが点灯し、OPEN終了後に正常消灯した
- 点灯色`#FFAD56`、グローなし、輝度ブーストなし、およびOPEN文字なしの外観を確認した
- Open Timeが数msの極短OPENでもイベントを取りこぼさず、UI上で約100 ms以上点灯し、DSPの実際のOPEN時間が延長されないことを確認した
- Open Timeが0の場合は点灯せず、実際に`GateState::open`へ入らない0秒OPENをUIイベントとして扱わないことを確認した
- Editorを閉じている間に完了した過去OPENは、Editor再生成時に遅れて表示されなかった
- DSPが現在OPEN中にEditorを再生成すると即時点灯し、再生成時点から最低100 ms表示された
- SHOTとRETRIGの双方で既存ゲート動作に回帰がなく、OPENインジケーターが正常に追従した
- 960×540および640×360でOPENインジケーターが正常に動作し、既存UIレイアウトに崩れがなかった
- 640×360でもNDR音価変更、BPM動的表示、およびComboBoxが正常に動作し、既存UIへの回帰がなかった
- OPENインジケーターの基準bounds`301, 99, 208, 208`が維持された
- APVTS、DAW Automation、およびPlugin stateに変更がなかった
- ARMED、OPEN、LOCKOUT、SHOT、RETRIG、およびDSPゲート動作の意味に変更がなかった
- 既存パラメータ初期値は使いやすく変更不要と判断され、現行値を維持した
- 開発者用パネルを残し、`IsDebug`方針を含めて変更しなかった

以上のビルド、配置、機能、Editorライフサイクル、960×540／640×360、および既存機能回帰の確認項目はすべて合格とし、UI-3第10単位「OPENインジケーターの動的連動」を正式完了とする。

### UI-3第11単位の開発者用パネル基盤受入れ条件（完了済み）

`isDebug == false`では、以下を確認する。

- 現在の通常UIが従来どおり表示される
- 基準`960 × 540`、最小`640 × 360`、最大`1920 × 1080`、および固定16:9を維持する
- 既存Slider、ComboBox、Label、OPENインジケーター、およびNote Duration Referenceの配置に意図しない変化がない
- DeveloperPanelが表示されない

`isDebug == true`では、以下を確認する。

- 初期Editorサイズが`1500 × 540`となる
- 左の960×540相当の通常UIが現在と同じ配置を維持する
- 右側に540×540相当のDeveloperPanelが表示される
- DeveloperPanelの背景色が`#2E3134`、枠色が`#565B61`となる
- 通常UIとDeveloperPanelの間に外側の隙間がない
- `1000 × 360`まで縮小でき、`3000 × 1080`まで拡大できる
- Editor全体が25:9の固定比を維持する
- 通常UIとDeveloperPanelが同じ倍率で一様に拡大・縮小される
- Apply、Reset、Copy Settings、Mapping入力、およびその他の調整機能が存在しない

両モードで、既存のAudioProcessorValueTreeState Attachments、SafeTextSlider、OPENインジケーター、Note Duration Reference、約60 Hz Timer、DSP、および音声出力に変更または回帰がないことを確認する。CMake構成、Windows x64 Releaseビルド、VST3テスト配置、およびAbleton Liveによる手動受入れは、本単位の実装後に別工程で行う。

#### 2026-08-07 Windows x64 Release／Ableton Live受入れ結果

Draft 0.23に基づくUI-3第11単位「開発者用パネル基盤」について、Windows x64 Releaseビルド、VST3テスト配置、およびユーザーによるAbleton Live上の手動受入れを実施した。

- `isDebug == false`の通常モードは960×540および640×360で合格し、DeveloperPanelが表示されず、既存Slider、ComboBox、OPENインジケーター、およびNote Duration Referenceを含む通常UIに意図しないレイアウトまたは機能回帰がないことを確認した
- `isDebug == true`のDebugモードは初期1500×540で合格し、左側の960×540通常UIと右側の540×540 DeveloperPanelが仕様どおり表示された
- DeveloperPanelの背景、枠、および通常UIとの境界が仕様どおりであることを確認した
- Debugモードの縮小、拡大、1000×360側の縮小、および25:9固定リサイズが合格し、通常UIとDeveloperPanelが同じ倍率で一様に拡大・縮小された
- Apply、Reset、Copy Settings、Mapping入力、およびその他の調整機能が存在せず、本単位の非対象仕様どおりであることを確認した
- `isDebug == true`のReleaseビルドで発生した2件のC4702は、`TimeGateAudioProcessorEditor::resized()`を`if constexpr (isDebug) { ... } else { ... }`構造へ整理して解消した
- 最終配布状態はfile-localな`isDebug == false`へ戻し、Windows x64 Releaseを警告0、エラー0で再ビルドしてVST3を再配置した
- Processor、DSP、AudioProcessorValueTreeState、OPENインジケーター、およびNote Duration Referenceに変更または回帰がないことを確認した

以上の通常モード、Debugモード、ビルド、配置、および既存機能回帰の確認項目はすべて合格とし、UI-3第11単位「開発者用パネル基盤」を正式完了とする。

### 開発者用パネル完成時の受入れ条件（後工程）

- IsDebug = 0で表示されない
- IsDebug = 1で通常UIの右側へ表示される
- 表示時にプラグインウィンドウの横幅が広がる
- Applyが動作する
- Resetが動作する
- Copy Settingsが動作する
- Copy Settingsの結果から全調整値を確認できる
- 調整値がDAWオートメーション一覧へ現れない
- 調整値が通常ユーザーのパラメータ保存状態を変更しない
- マッピング調整のたびに再ビルドする必要がない
- IsDebugの切り替え自体は再ビルドで行う

## 24. 確定済みプロジェクト設定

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
- 配置場所: external/JUCE
- JUCEはGit submoduleとして`external/JUCE`に追加済みとする
- 固定コミット: `91ad83ae34a81e0833b1a2b0866f54846370ae53`
- CMakeでは`add_subdirectory(external/JUCE)`を使用する

### 音声チャンネル構成

初期版で対応する構成は以下だけとする。

- モノラル入力 → モノラル出力
- ステレオ入力 → ステレオ出力

以下も明記する。

- 入出力のチャンネル数は一致させる
- モノラルからステレオ、またはステレオからモノラルへの自動変換は行わない
- 上記以外のチャンネル構成は受け付けない
- ステレオ時は、同じサンプル位置における左右チャンネルの絶対値のうち大きい方を検出入力とし、1つの共有検出エンベロープと1つの共有ゲート状態を使用する

### GitHub管理方針

- GitHubリポジトリは当面Privateとする
- GitHubリモートはまだ作成しない
- commitやpushは、ユーザーの指示に従って段階的に行う

## 25. 未決事項

以下を未決事項として残す。

- 通常UIにおけるThreshold操作マッピングの正確な区分境界
- 通常UIにおけるThreshold各領域への正確なノブ可動域配分
- 通常UIにおけるThreshold区分境界の正確な補間方法
- 通常UIにおけるOpen Time／Lockout Timeの正確な非線形カーブ
- 通常UIにおけるOpen Time／Lockout Time操作マッピングの区分境界
- 通常UIにおけるOpen Time／Lockout Time各領域への正確なノブ可動域配分
- 通常UIの時間操作マッピングでskew factorまたは区分マッピングのどちらを使用するか
- 開発者用パネル内部の余白および将来の調整項目の正確な配置
- UI-3第6単位で確定したTrigger Mode ComboBoxの左内側余白と右端の矢印領域、UI-3第7単位で確定したNote Duration Reference各静的内容領域の配置から生じる余白、およびUI-3第9単位で同じComboBox余白と確定boundsを使用するNDR音価選択を除くUIの余白
- UI-3第3単位で確定した5個の静的パラメータ名Label、UI-3第5単位で確定した4個のSlider TextBox、UI-3第6単位で確定したTrigger Mode ComboBox／PopupMenu、UI-3第7単位で確定したNote Duration Referenceの静的文字、およびUI-3第9単位で同じLookAndFeelを使用するNDR音価選択ComboBox／PopupMenuを除くUI全体のフォントサイズ
- UI-3第2単位で確定したメインパネル外枠、縦区切り線、およびOPENインジケーター枠、UI-3第4単位で確定したロータリーノブの背景円弧、値円弧、およびポインター、UI-3第5単位で確定したSlider TextBoxの通常枠および編集focus枠、UI-3第6単位で確定したTrigger Mode ComboBoxの枠およびPopupMenuの外枠、ならびにUI-3第9単位で同じLookAndFeelを使用するNDR音価選択ComboBoxの枠およびPopupMenuの外枠を除く線幅
- 独自ノブ操作マッピングの詳細
- 実装後の視認性確認で調整する細部
- JUCEライセンス条件と配布形態の最終確認

UI-3第8単位のBPM共有型、取得不能表現、Timer周期、即時更新、停止中に`processBlock()`が呼ばれない場合の扱い、および固定`1/16`の換算・表示には未決事項を残さない。UI-3第9単位の音価選択ComboBox／PopupMenu外観、bounds、6音価と換算式、初期選択、音価変更直後の即時更新、Timer継続、およびEditorローカル状態の扱いにも未決事項を残さない。UI-3第10単位のDSPからUIへの通知、OPEN開始counter、現在OPEN共有値、atomicのmemory order、Editor生成時の基準同期、短いOPENイベントの検出、100 ms保持の時刻管理、単一TimerとNote Duration Referenceの500 ms更新の共存、点灯色、輝度、グロー、およびboundsにも未決事項を残さない。

UI-3第11単位のIsDebug定義場所、既定値、切り替え方法、通常／Debugモードの論理サイズ、サイズ範囲、固定アスペクト比、共通スケーリング、DeveloperPanelの論理bounds、所有方法、背景色、枠色、見出しなし外観、および明示的な非対象には未決事項を残さない。DeveloperPanel内部の将来の調整項目と配置、および独自ノブ操作マッピングの詳細は後工程の未決事項として維持する。

上記に残した項目を推測で確定しないでください。
