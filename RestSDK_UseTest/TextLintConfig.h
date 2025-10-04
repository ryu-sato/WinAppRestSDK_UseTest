#pragma once
#include <Windows.h>
#include <list>
#include <string>
#include <tchar.h>

/* textlint のルール設定クラス */
class TextLintRuleConfig {
private:
	/* 変数群 */
	std::wstring strRuleName = _T("");              // ルール名
	bool bEnabled = false;                     // ルールの有効有無
	int nEvaluateWeight = 0;                   // 校正結果の重み（値が大きいほど重要）
	std::list<std::wstring> *listOptionString;  // ルールに付随するオプションリスト（Jsonのオブジェクト形式と同様。オブジェクトを囲む "{}" はない。）

public:
	/* 関数群 */
	TextLintRuleConfig(std::wstring strRuleName, bool bEnabled,
		int nEvaluateWeight, std::list<std::wstring> *listOptionString);  // コンストラクタ
	~TextLintRuleConfig();                                               // デストラクタ
	std::wstring getRuleName(void);                                       // 設定ルール名を取得する
	bool getEnabled(void);                                               // 設定ルールの有効・無効を取得する
	int getEvaluateWeight(void);                                         // 設定ルールの校正結果に付ける重みを取得する
	std::list<std::wstring> getListOptionString(void);                    // 設定ルールのオプションを取得する
};

/* BkTextLintAdapterConfig の設定クラス */
class TextLintConfig {
protected:
	/* 変数群 */
	std::wstring strConfigFilePath;                           // 設定ファイルへのパス
	std::list<TextLintRuleConfig *> listTextLintRuleConfig;  // ルール設定
	bool bEnableEvaluateValueThreshold = false;              // 校正結果の重みに対する閾値を有効有無
	int nEvaluateValueThreshold = 0;                         // 校正結果の重みに対する閾値
	std::wstring strTextLintCmdPath = _T("C:\\Users\\tatsurou\\AppData\\Roaming\\npm\\textlint.cmd");  // textlint コマンドへのパス
	const std::wstring strIniSectionName = _T("BkTextLintAdapter");

	/* 関数群 */
	TextLintConfig(void);                                    // コンストラクタ
	bool checkConfigIntegrity();                             // 設定の整合性をチェックする

public:
	/* 関数群 */
	~TextLintConfig(void);                                                  // デストラクタ
	static TextLintConfig *getInstance(void);                               // インスタンスを取得する
	void setConfigFilePath(std::wstring strConfigFilePath);                  // 設定ファイルへのパスを設定する
	std::wstring getConfigFilePath(void);                                    // 設定ファイルへのパスを取得する
	void setEvaluateValueThreshold(int nThreshold);                         // 校正結果の重みに対する送信可否の閾値を設定する
	int getEvaluateValueThreshold(void);                                    // 校正結果の重みに対する送信可否の閾値を取得する
	void setEnableEvaluateValueThreshold(bool bEnableThreshold);            // 校正結果の重みに対する送信可否を設定する
	bool getEnableEvaluateValueThreshold(void);                             // 校正結果の重みに対する送信可否を取得する
	void setTextLintCmdPath(std::wstring strTextLintCmdPath);                // textlint コマンドへのパスを設定する
	std::wstring getTextLintCmdPath(void);                                   // textlint コマンドへのパスを取得する
	TextLintRuleConfig *getTextLintRuleConfig(std::wstring strRuleName);     // ルール設定を取得する
	std::wstring getTextLintConfigAsJson(void);                              // ルール設定を取得する（JSON）
	bool readConfigFile(std::wstring strConfigFilePath);                     // ファイルから設定を読み込む
	bool readConfigFile();                                                  // ファイルから設定を読み込む
	bool saveConfigFile(std::wstring strConfigFilePath);                     // ファイルへ設定を保存する
	bool saveConfigFile();                                                  // ファイルへ設定を保存する
	void initWindow(HINSTANCE hInstance);                                   // ダイアログボックスを初期化する
	void closeWindow();                                                     // ダイアログボックスを閉じる
};
