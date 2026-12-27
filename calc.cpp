#define NOMINMAX
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <commctrl.h>

#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <string>
#include <string_view>

namespace {
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

constexpr auto showLength = 5min;
constexpr auto sceneLength = 5s;
constexpr UINT_PTR showTimer = 1;
constexpr std::size_t inputLimit = 48;
constexpr int clearKey = 100;
constexpr int eraseKey = 101;
constexpr int equalsKey = 102;
constexpr int characterKey = 200;

constexpr std::array typingScenes{
    L"数字係が目を覚ましました。",
    L"そろばんの珠に出欠を取りました。",
    L"式の左端に玄関マットを敷きました。",
    L"小数点用の座布団を干しました。",
    L"押されたキーに通し番号を付けました。",
    L"電卓の裏側で拍手が一回ありました。",
    L"余った括弧を傘立てに戻しました。",
    L"数字の靴ひもを結び直しました。",
    L"筆算係が湯呑みを持ってきました。",
    L"演算記号の印鑑を朱肉に浸しました。",
    L"ゼロの穴に落とし物がないか見ました。",
    L"計算用の廊下をモップがけしました。",
    L"式の見学席が一席埋まりました。",
    L"前のキーに回覧板を渡しました。",
    L"数字たちが互いに会釈しました。",
    L"計算の前に机の向きを北にそろえました。",
};

constexpr std::array showScenes{
    L"計算依頼を封筒に入れています。",
    L"封筒の宛名を鉛筆で清書しています。",
    L"鉛筆を削った木くずを並べています。",
    L"封筒の角を四つ数えています。",
    L"受付窓口のカーテンを開けています。",
    L"受付番号札をぬるま湯で温めています。",
    L"数字の靴を小さい順に並べています。",
    L"演算記号の名札を付け直しています。",
    L"小数点の座席を一つ空けています。",
    L"マイナス記号に薄手の上着を貸しています。",
    L"式の記念写真で全員の目が開くのを待っています。",
    L"写真の裏に今日の天気を書いています。",
    L"そろばん係が机の高さを測っています。",
    L"そろばんの珠に好きな色を聞いています。",
    L"筆算係が余白に定規を置いています。",
    L"消しゴムの角に保護カバーを付けています。",
    L"繰り上がり用の階段を拭いています。",
    L"繰り下がり用の手すりを磨いています。",
    L"計算の前に全員で静かに伸びをしています。",
    L"分数担当を別室まで送っています。",
    L"余りのために小皿を出しています。",
    L"小皿の柄が全員の好みに合うか聞いています。",
    L"途中式にお茶を出しています。",
    L"お茶の湯気が数字に触れないようにしています。",
    L"答えの大きさを見ずに箱を選んでいます。",
    L"箱の底に緩衝材を敷いています。",
    L"緩衝材の一粒ずつにお礼を言っています。",
    L"箱の外側に天地無用の札を貼っています。",
    L"札がまっすぐか廊下の端から見ています。",
    L"廊下ですれ違った定規に道を譲っています。",
    L"検算委員会の椅子を円形に並べています。",
    L"空席がないか椅子に直接聞いています。",
    L"委員会の議事録に「異議なし」と書いています。",
    L"議事録のページを扇風機なしで乾かしています。",
    L"静電気で浮いた紙を机に戻しています。",
    L"紙の端にしおりを挟んでいます。",
    L"答えの背景色を封筒の色と見比べています。",
    L"答えを運ぶ台車の車輪を鳴らないように拭いています。",
    L"廊下の曲がり角に誘導係を置いています。",
    L"台車が通り過ぎるまで机の脚を見張っています。",
    L"エレベーターの開ボタンに会釈しています。",
    L"到着音が鳴り終わるのを聞いています。",
    L"答えの発表台に布をかけています。",
    L"布の四隅で風向きを確かめています。",
    L"発表台の足元から予備のゼロを片づけています。",
    L"マイクに向かって無言で発声練習をしています。",
    L"照明係が数字に影をかけない角度を探しています。",
    L"客席の最後列に双眼鏡を配っています。",
    L"幕の左右に立つ係が目を合わせています。",
    L"幕のひもに付いた結び目の名前を思い出しています。",
    L"開幕前の拍手を小袋に分けています。",
    L"拍手の袋から一つ取り出して試しています。",
    L"答えの前に読む予定の挨拶を折りたたんでいます。",
    L"挨拶を入れたポケットのボタンを留めています。",
    L"発表係が一歩だけ前に出ています。",
    L"発表係がその一歩の位置を直しています。",
    L"幕を開ける係が両袖をまくっています。",
    L"客席の最後の咳払いが終わるのを待っています。",
    L"最後の封印をはがしています。",
    L"答えの前にそっと一礼しています。",
};
static_assert(showScenes.size() == static_cast<std::size_t>(showLength / sceneLength));

enum class Error { syntax, zeroDivision, range };
enum class Mode { editing, waiting, result };

class Parser {
public:
    explicit Parser(std::string_view text) : text_(text) {}

    double evaluate() {
        const double value = sum();
        if (position_ != text_.size()) {
            throw Error::syntax;
        }
        return value;
    }

private:
    bool take(char expected) {
        if (position_ < text_.size() && text_[position_] == expected) {
            ++position_;
            return true;
        }
        return false;
    }

    static double checked(double value) {
        if (!std::isfinite(value)) {
            throw Error::range;
        }
        return value;
    }

    double sum() {
        double value = product();
        for (;;) {
            if (take('+')) {
                value = checked(value + product());
            } else if (take('-')) {
                value = checked(value - product());
            } else {
                return value;
            }
        }
    }

    double product() {
        double value = operand();
        for (;;) {
            if (take('*')) {
                value = checked(value * operand());
            } else if (take('/')) {
                const double divisor = operand();
                if (divisor == 0.0) {
                    throw Error::zeroDivision;
                }
                value = checked(value / divisor);
            } else {
                return value;
            }
        }
    }

    double operand() {
        if (take('-')) {
            return -operand();
        }
        if (take('+')) {
            return operand();
        }
        if (take('(')) {
            const double value = sum();
            if (!take(')')) {
                throw Error::syntax;
            }
            return value;
        }

        double value{};
        const char* first = text_.data() + position_;
        const char* last = text_.data() + text_.size();
        const auto conversion = std::from_chars(first, last, value);
        if (conversion.ec == std::errc::result_out_of_range) {
            throw Error::range;
        }
        if (conversion.ec != std::errc{}) {
            throw Error::syntax;
        }
        position_ = static_cast<std::size_t>(conversion.ptr - text_.data());
        return checked(value);
    }

    std::string_view text_;
    std::size_t position_{};
};

bool isOperator(char key) {
    return key == '+' || key == '-' || key == '*' || key == '/';
}

bool isInput(WPARAM key) {
    return (key >= '0' && key <= '9') || key == '.' ||
           key == '(' || key == ')' ||
           key == '+' || key == '-' || key == '*' || key == '/';
}

std::wstring expressionLabel(std::string_view expression) {
    std::wstring label;
    for (char key : expression) {
        if (key == '*') {
            label += L'×';
        } else if (key == '/') {
            label += L'÷';
        } else {
            label += static_cast<wchar_t>(key);
        }
    }
    return label;
}

class Calculator {
public:
    bool create(HWND window) {
        window_ = window;
        font_ = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Yu Gothic UI");
        displayFont_ = CreateFontW(-24, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Yu Gothic UI");

        control(L"STATIC", L"五分電卓", SS_LEFT, 20, 16, 380, 26);
        display_ = control(L"EDIT", L"0", WS_BORDER | ES_READONLY | ES_RIGHT | ES_AUTOHSCROLL,
                           20, 50, 440, 40, 10, displayFont_);
        phase_ = control(L"STATIC", L"計算式を入力", SS_LEFT, 20, 110, 440, 26, 11);
        detail_ = control(L"STATIC", L"Enter または「=」で発表の準備が始まります。",
                          SS_LEFT, 20, 140, 440, 48, 12);
        progress_ = control(PROGRESS_CLASSW, L"", 0, 20, 196, 440, 12, 13);
        if (!display_ || !phase_ || !detail_ || !progress_) {
            return false;
        }
        SendMessageW(progress_, PBM_SETRANGE32, 0, static_cast<LPARAM>(showScenes.size()));

        struct Key { const wchar_t* label; int id; };
        constexpr Key keys[][4]{
            {{L"C / 中止", clearKey}, {L"⌫", eraseKey}, {L"(", characterKey + '('}, {L")", characterKey + ')'}},
            {{L"7", characterKey + '7'}, {L"8", characterKey + '8'}, {L"9", characterKey + '9'}, {L"÷", characterKey + '/'}},
            {{L"4", characterKey + '4'}, {L"5", characterKey + '5'}, {L"6", characterKey + '6'}, {L"×", characterKey + '*'}},
            {{L"1", characterKey + '1'}, {L"2", characterKey + '2'}, {L"3", characterKey + '3'}, {L"−", characterKey + '-'}},
            {{L"0", characterKey + '0'}, {L".", characterKey + '.'}, {L"=", equalsKey}, {L"+", characterKey + '+'}},
        };
        for (int row = 0; row < 5; ++row) {
            for (int column = 0; column < 4; ++column) {
                const auto& key = keys[row][column];
                HWND button = control(L"BUTTON", key.label, BS_PUSHBUTTON,
                                      20 + column * 112, 224 + row * 45, 104, 38, key.id);
                if (!button) {
                    return false;
                }
                if (key.id != clearKey) {
                    inputButtons_[inputButtonCount_++] = button;
                }
            }
        }
        control(L"STATIC", L"Enter で計算　/　Esc で中止・クリア", SS_LEFT, 20, 454, 440, 28);
        return true;
    }

    ~Calculator() {
        if (displayFont_) {
            DeleteObject(displayFont_);
        }
        if (font_) {
            DeleteObject(font_);
        }
    }

    void press(int id) {
        if (id == clearKey) {
            clear();
            return;
        }
        if (mode_ == Mode::waiting) {
            return;
        }
        if (id == equalsKey) {
            if (mode_ == Mode::editing && !expression_.empty()) {
                beginShow();
            }
        } else if (id == eraseKey) {
            if (!expression_.empty()) {
                if (mode_ == Mode::result && expression_.find('e') != std::string::npos) {
                    expression_.clear();
                } else {
                    expression_.pop_back();
                }
                editScene();
            }
        } else if (id >= characterKey && isInput(id - characterKey)) {
            const char key = static_cast<char>(id - characterKey);
            if (mode_ == Mode::result && !isOperator(key)) {
                expression_.clear();
            }
            if (expression_.size() == inputLimit) {
                setStatus(L"入力欄が満席です", L"48文字まで入力できます。");
                return;
            }
            expression_ += key;
            editScene();
        }
    }

    void advanceShow() {
        if (mode_ != Mode::waiting) {
            return;
        }
        KillTimer(window_, showTimer);
        const auto now = Clock::now();
        const auto elapsed = now - started_;
        if (elapsed >= showLength) {
            mode_ = Mode::result;
            expression_ = answer_;
            updateDisplay();
            SendMessageW(progress_, PBM_SETPOS, showScenes.size(), 0);
            setStatus(L"計算結果", L"五分間の準備が終わりました。");
            enableInput(true);
            return;
        }

        const auto scene = static_cast<std::size_t>(elapsed / sceneLength);
        const auto remaining = std::chrono::ceil<std::chrono::seconds>(showLength - elapsed).count();
        const auto seconds = remaining % 60;
        const auto status = L"発表準備 " + std::to_wstring(scene + 1) + L"/60　残り " +
                            std::to_wstring(remaining / 60) + L":" +
                            (seconds < 10 ? L"0" : L"") + std::to_wstring(seconds);
        setStatus(status.c_str(), showScenes[scene]);
        SendMessageW(progress_, PBM_SETPOS, scene + 1, 0);

        const auto next = started_ + sceneLength * static_cast<int>(scene + 1);
        const auto delay = std::chrono::ceil<std::chrono::milliseconds>(next - Clock::now()).count();
        if (!SetTimer(window_, showTimer, static_cast<UINT>(delay > 0 ? delay : 1), nullptr)) {
            mode_ = Mode::editing;
            enableInput(true);
            SendMessageW(progress_, PBM_SETPOS, 0, 0);
            setStatus(L"発表準備を中断しました", L"タイマーを開始できませんでした。");
        }
    }

private:
    HWND control(const wchar_t* className, const wchar_t* label, DWORD style,
                 int x, int y, int width, int height, int id = 0, HFONT font = nullptr) {
        const HWND child = CreateWindowExW(0, className, label, WS_CHILD | WS_VISIBLE | style,
                                           x, y, width, height, window_,
                                           reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                           GetModuleHandleW(nullptr), nullptr);
        if (child) {
            SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(font ? font : font_), FALSE);
        }
        return child;
    }

    void enableInput(bool enabled) {
        for (HWND button : inputButtons_) {
            EnableWindow(button, enabled);
        }
    }

    void setStatus(const wchar_t* phase, const wchar_t* detail) {
        SetWindowTextW(phase_, phase);
        SetWindowTextW(detail_, detail);
    }

    void updateDisplay() {
        SetWindowTextW(display_, expression_.empty() ? L"0" : expressionLabel(expression_).c_str());
    }

    void editScene() {
        if (mode_ == Mode::result) {
            SendMessageW(progress_, PBM_SETPOS, 0, 0);
        }
        mode_ = Mode::editing;
        updateDisplay();
        const wchar_t* scene = typingScenes[typingStep_ % typingScenes.size()];
        ++typingStep_;
        setStatus(L"入力受付中", scene);
    }

    void clear() {
        const bool cancelled = mode_ == Mode::waiting;
        KillTimer(window_, showTimer);
        mode_ = Mode::editing;
        expression_.clear();
        answer_.clear();
        enableInput(true);
        updateDisplay();
        SendMessageW(progress_, PBM_SETPOS, 0, 0);
        setStatus(L"計算式を入力", cancelled ? L"発表の準備を中止しました。" : L"入力欄を空にしました。");
    }

    void beginShow() {
        try {
            const double value = Parser(expression_).evaluate();
            char buffer[64];
            const auto formatted = std::to_chars(buffer, buffer + sizeof(buffer),
                                                 value == 0.0 ? 0.0 : value,
                                                 std::chars_format::general, 15);
            if (formatted.ec != std::errc{}) {
                throw Error::range;
            }
            answer_.assign(buffer, formatted.ptr);
        } catch (Error error) {
            switch (error) {
            case Error::syntax:
                setStatus(L"式を確認してください", L"数字、演算記号、括弧の並びを確認してください。");
                break;
            case Error::zeroDivision:
                setStatus(L"ゼロで割ることはできません", L"割る数を変えてください。");
                break;
            case Error::range:
                setStatus(L"計算できる範囲を超えました", L"数字を変えてください。");
                break;
            }
            return;
        }

        started_ = Clock::now();
        mode_ = Mode::waiting;
        enableInput(false);
        advanceShow();
    }

    HWND window_{};
    HWND display_{};
    HWND phase_{};
    HWND detail_{};
    HWND progress_{};
    HFONT font_{};
    HFONT displayFont_{};
    std::array<HWND, 19> inputButtons_{};
    std::size_t inputButtonCount_{};
    std::size_t typingStep_{};
    Mode mode_{Mode::editing};
    Clock::time_point started_{};
    std::string expression_;
    std::string answer_;
};

LRESULT CALLBACK windowProcedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_NCCREATE) {
        const auto* details = reinterpret_cast<const CREATESTRUCTW*>(lparam);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(details->lpCreateParams));
    }
    auto* calculator = reinterpret_cast<Calculator*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    switch (message) {
    case WM_CREATE:
        return calculator->create(window) ? 0 : -1;
    case WM_COMMAND:
        if (HIWORD(wparam) == BN_CLICKED) {
            calculator->press(LOWORD(wparam));
            return 0;
        }
        break;
    case WM_TIMER:
        if (wparam == showTimer) {
            calculator->advanceShow();
            return 0;
        }
        break;
    case WM_DESTROY:
        KillTimer(window, showTimer);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showWindow) {
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_PROGRESS_CLASS};
    if (!InitCommonControlsEx(&controls)) {
        return 1;
    }

    constexpr wchar_t windowClass[] = L"FiveMinuteCalculatorWindow";
    WNDCLASSW definition{};
    definition.lpfnWndProc = windowProcedure;
    definition.hInstance = instance;
    definition.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    definition.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    definition.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    definition.lpszClassName = windowClass;
    if (!RegisterClassW(&definition)) {
        return 1;
    }

    Calculator calculator;
    constexpr DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT size{0, 0, 480, 488};
    AdjustWindowRect(&size, style, FALSE);
    const HWND window = CreateWindowExW(0, windowClass, L"五分電卓", style,
                                       CW_USEDEFAULT, CW_USEDEFAULT, size.right - size.left,
                                       size.bottom - size.top, nullptr, nullptr, instance, &calculator);
    if (!window) {
        return 1;
    }
    ShowWindow(window, showWindow);

    MSG message{};
    BOOL status;
    while ((status = GetMessageW(&message, nullptr, 0, 0)) > 0) {
        if (message.message == WM_KEYDOWN) {
            if (message.wParam == VK_RETURN) {
                calculator.press(equalsKey);
                continue;
            }
            if (message.wParam == VK_ESCAPE || message.wParam == VK_DELETE) {
                calculator.press(clearKey);
                continue;
            }
            if (message.wParam == VK_BACK) {
                calculator.press(eraseKey);
                continue;
            }
        }
        if (message.message == WM_CHAR) {
            if (message.wParam == '=') {
                calculator.press(equalsKey);
                continue;
            }
            if (isInput(message.wParam)) {
                calculator.press(characterKey + static_cast<int>(message.wParam));
                continue;
            }
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return status == -1 ? 1 : static_cast<int>(message.wParam);
}
