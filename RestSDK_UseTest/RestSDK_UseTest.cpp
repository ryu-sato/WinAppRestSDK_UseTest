#include <list>
#include <cpprest/json.h>  // 参考情報：https://github.com/Microsoft/cpprestsdk
#include <cpprest/asyncrt_utils.h>
#include "RestSDK_UseTest.h"
#include "TextLintConfig.h"

void RestSDK::display(void) {
	std::string strJSON = "{ \"rules\": {  } }";

	/* テストデータを追加する。 */
	std::list<TextLintRuleConfig *> listTextLintRuleConfig;  // ルール設定
	std::list<std::wstring> *listOptionString;
	listOptionString = new std::list<std::wstring>();
	listOptionString->push_back(_T("\"max\": 3"));
	listTextLintRuleConfig.push_back(new TextLintRuleConfig(_T("\"max-ten\""), true, 10, listOptionString));
	listTextLintRuleConfig.push_back(new TextLintRuleConfig(_T("\"spellcheck-tech-word\""), true, 50, NULL));
	listTextLintRuleConfig.push_back(new TextLintRuleConfig(_T("\"no-mix-dearu-desumasu\""), true, 10, NULL));
	listTextLintRuleConfig.push_back(new TextLintRuleConfig(_T("\"preset-jtf-style\""), true, 500, NULL));

	/* テストの JSON データをパースして標準出力する。 */
	std::wstring strTextLintConfigAsJson;
	strTextLintConfigAsJson.reserve(1024);
	strTextLintConfigAsJson += _T("\{");
	if (listTextLintRuleConfig.size() > 0) {
		strTextLintConfigAsJson += _T("\"rules\":{");
	}
	for (auto iteRule = listTextLintRuleConfig.cbegin(); iteRule != listTextLintRuleConfig.cend();) {
		TextLintRuleConfig *c = *iteRule;
		strTextLintConfigAsJson += _T("\"") + c->getRuleName() + _T("\":");
		std::list<std::wstring> listOptionString = c->getListOptionString();
		if (listOptionString.size() == 0) {
			strTextLintConfigAsJson += (c->getEnabled() ? _T("true") : _T("false"));
		}
		else {
			strTextLintConfigAsJson += _T("{");
			for (auto iteOpt = listOptionString.cbegin(); iteOpt != listOptionString.cend();) {
				strTextLintConfigAsJson += ((std::wstring)*iteOpt);
				iteOpt++;
				if (iteOpt != listOptionString.cend())
					strTextLintConfigAsJson += _T(",");
			}
			strTextLintConfigAsJson += _T("}");
		}
		iteRule++;
		if (iteRule != listTextLintRuleConfig.cend()) {
			strTextLintConfigAsJson += _T(",");
		}
	}
	if (listTextLintRuleConfig.size() > 0) {
		strTextLintConfigAsJson += _T("}");
	}
	strTextLintConfigAsJson += _T("}");

	/* JSON のパースを行う。 */
	utility::stringstream_t ssTextLintConfig;
	std::error_code ecTextLintConfig;
	ssTextLintConfig << strTextLintConfigAsJson;
	web::json::value jsvTextLintConfig =
		web::json::value::parse(ssTextLintConfig, ecTextLintConfig);
	if (jsvTextLintConfig.is_null()) {
		throw _T("TextLintConfig::readConfigFile() failed. cannot parse TextLintConfig.");
		ssTextLintConfig.str(U("{}"));
		jsvTextLintConfig = web::json::value::parse(ssTextLintConfig, ecTextLintConfig);
	}
	web::json::value jsvRuleArray = jsvTextLintConfig.at(U("rules"));
	for each (std::pair<utility::string_t, web::json::value> jsvRuleItem
		in jsvRuleArray.as_object()) {
		std::string strRuleName =
			utility::conversions::to_utf8string(jsvRuleItem.first);
		bool bRuleEnabled = false;
		std::list<std::string> *listOptionString = NULL;
		switch (jsvRuleItem.second.type()) {
		case web::json::value::value_type::Boolean:  // ルールにオプションがない場合
			bRuleEnabled = jsvRuleItem.second.as_bool();
			break;
		case web::json::value::value_type::Object:   // ルールにオプションがある場合
			bRuleEnabled = true;
			listOptionString = new std::list<std::string>();
			for each (std::pair<utility::string_t, web::json::value> jsvRuleOptionItem
				in jsvRuleItem.second.as_object()) {
				std::string strRuleOptionItem =
					utility::conversions::to_utf8string(U("\"") + jsvRuleOptionItem.first + U("\":")
					+ jsvRuleOptionItem.second.serialize());
				listOptionString->push_back(strRuleOptionItem);
			}
			break;
		}
	}

	std::cout << _T("hoge") << std::endl;
}



/* TextLintRuleConfig
textlint のルール設定クラス */

/* コンストラクタ */
TextLintRuleConfig::TextLintRuleConfig(std::wstring strRuleName, bool bEnabled,
	int nEvaluateWeight, std::list<std::wstring> *listOptionString)
{
	this->strRuleName = strRuleName;
	this->bEnabled = bEnabled;
	this->nEvaluateWeight = nEvaluateWeight;
	this->listOptionString = listOptionString;
}

/* デストラクタ */
TextLintRuleConfig::~TextLintRuleConfig(void)
{
	if (this->listOptionString) {
		delete this->listOptionString;
		this->listOptionString = NULL;
	}
}

/* 設定ルール名を取得する */
std::wstring TextLintRuleConfig::getRuleName(void)
{
	return this->strRuleName;
}

/* 設定ルールの有効・無効を取得する */
bool TextLintRuleConfig::getEnabled(void)
{
	return this->bEnabled;
}

/* 設定ルールの校正結果に付ける重みを取得する */
int TextLintRuleConfig::getEvaluateWeight(void)
{
	return this->nEvaluateWeight;
}

/* 設定ルールのオプションを取得する */
std::list<std::wstring> TextLintRuleConfig::getListOptionString()
{
	std::list<std::wstring> listCopy;
	if (this->listOptionString) {
		for each (std::wstring s in *this->listOptionString)
			listCopy.push_back(s);
	}
	return listCopy;
}


/* TextLintConfig
設定クラス */

/* コンストラクタ */
TextLintConfig::TextLintConfig(void)
{
}

/* デストラクタ */
TextLintConfig::~TextLintConfig(void)
{
}

/* インスタンスを取得する */
TextLintConfig *TextLintConfig::getInstance(void)
{
	static TextLintConfig instance;
	return &instance;
}

/* 設定ファイルへのパスを設定する */
void TextLintConfig::setConfigFilePath(std::wstring strConfigFilePath)
{
	if (strConfigFilePath.length() == 0)
		return;
	this->strConfigFilePath = strConfigFilePath;
}

/* 設定ファイルへのパスを取得する */
std::wstring TextLintConfig::getConfigFilePath(void)
{
	return this->strConfigFilePath;
}

/* 校正結果の重みに対する送信可否の閾値を設定する */
void TextLintConfig::setEvaluateValueThreshold(int nThreshold)
{
	this->nEvaluateValueThreshold = nThreshold;
}

/* 校正結果の重みに対する送信可否の閾値を取得する */
int TextLintConfig::getEvaluateValueThreshold(void)
{
	return this->nEvaluateValueThreshold;
}

/* 校正結果の重みに対する送信可否を設定する */
void TextLintConfig::setEnableEvaluateValueThreshold(bool bEnableThreshold)
{
	this->bEnableEvaluateValueThreshold = bEnableThreshold;
}

/* 校正結果の重みに対する送信可否を取得する */
bool TextLintConfig::getEnableEvaluateValueThreshold(void)
{
	return this->bEnableEvaluateValueThreshold;
}

/* ルール設定を取得する */
TextLintRuleConfig *TextLintConfig::getTextLintRuleConfig(std::wstring strRuleName)
{
	for each (TextLintRuleConfig *c in this->listTextLintRuleConfig)
		if (strRuleName.compare(c->getRuleName().c_str()) == 0)
			return c;
	return NULL;
}

/* ルール設定を取得する（JSON） */
std::wstring TextLintConfig::getTextLintConfigAsJson(void)
{
	return _T("");
}

/* ファイルから設定を読み込む */
bool TextLintConfig::readConfigFile()
{
	return this->readConfigFile(this->strConfigFilePath);
}

/* ファイルから設定を読み込む */
bool TextLintConfig::readConfigFile(std::wstring strConfigFilePath)
{
#define BKTLA_TEST1
#ifndef BKTLA_TEST
	/* INIファイルからデータを読み取り（データの最後はヌル文字が2つ続く）をクラスに格納する */
	TCHAR *szBufIniData = NULL;
	DWORD nBufIniDataLen = 10240;

#else // USE TEST DATA
	/* テストデータを追加する。 */
	this->strTextLintCmdPath = _T("C:\\Users\\tatsurou\\AppData\\Roaming\\npm\\textlint.cmd");
	this->strTextLintConfigFilePath = _T("C:\\Users\\tatsurou\\text-lint-rule.json");
	std::list<std::string> *listOptionString;
	listOptionString = new std::list<std::string>();
	listOptionString->push_back("\"max\": 3");
	this->listTextLintRuleConfig.push_back(new TextLintRuleConfig("\"max-ten\"", true, 10, listOptionString));
	this->listTextLintRuleConfig.push_back(new TextLintRuleConfig("\"spellcheck-tech-word\"", true, 50, NULL));
	this->listTextLintRuleConfig.push_back(new TextLintRuleConfig("\"no-mix-dearu-desumasu\"", true, 10, NULL));
	this->listTextLintRuleConfig.push_back(new TextLintRuleConfig("\"preset-jtf-style\"", true, 500, NULL));
	this->nEvaluateValueThreshold = 100;
#endif
	return true;
}

/* ファイルへ設定を保存する */
bool TextLintConfig::saveConfigFile()
{
	return this->saveConfigFile(this->strConfigFilePath);
}

/* ファイルへ設定を保存する */
bool TextLintConfig::saveConfigFile(std::wstring strConfigFilePath)
{
	return true;
}


/* private */
/* 設定の整合性をチェックする */
bool TextLintConfig::checkConfigIntegrity()
{
	// [INFO] ignore action.
	std::cout << "BkTextLintAdapterConfig::checkConfigIntegrity() is not implemented." << std::endl;

	/* [MEMO] textlintを実行するcmdファイルへのパスを設定ファイルに指定しているが、
	cmd ファイルが無くてもプラグインが動作するように、textlintから
	cmd ファイルを作成する方がよいかもしれない。 */
	/* [MEMO] jsonファイルを外部ファイルにするとクラスが持つデータと不整合が起きるので、
	BkTextLintAdapterを実行する都度生成する方がよさそう。 */
	/* [MEMO] textlintをテスト実行して解析できるところまでチェックできるとよい。*/
	return false;
}

/* textlint コマンドへのパスを設定する */
void TextLintConfig::setTextLintCmdPath(std::wstring strTextLintCmdPath)
{
	this->strTextLintCmdPath = strTextLintCmdPath;
}

/* textlint コマンドへのパスを取得する */
std::wstring TextLintConfig::getTextLintCmdPath(void)
{
	return this->strTextLintCmdPath;
}

/* ダイアログボックスを初期化する */
void TextLintConfig::initWindow(HINSTANCE hInstance)
{
}

/* ダイアログボックスを閉じる */
void TextLintConfig::closeWindow()
{
	/* 校正結果の画面を閉じる。 */
}


