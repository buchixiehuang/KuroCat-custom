#pragma once
#include <shobjidl.h>
#include <wrl.h>

// Register this sink per selected item so a directory counts once.
class RecycleResult final : public Microsoft::WRL::RuntimeClass<
    Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>, IFileOperationProgressSink> {
public:
    unsigned count = 0;
    IFACEMETHODIMP PreDeleteItem(DWORD flags, IShellItem*) override {
        return (flags & TSF_DELETE_RECYCLE_IF_POSSIBLE) ? S_OK : E_ABORT;
    }
    IFACEMETHODIMP PostDeleteItem(DWORD, IShellItem*, HRESULT result, IShellItem* recycled) override {
        if (SUCCEEDED(result) && recycled) ++count;
        return S_OK;
    }
    IFACEMETHODIMP StartOperations() override { return S_OK; }
    IFACEMETHODIMP FinishOperations(HRESULT) override { return S_OK; }
    IFACEMETHODIMP PreRenameItem(DWORD, IShellItem*, LPCWSTR) override { return S_OK; }
    IFACEMETHODIMP PostRenameItem(DWORD, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    IFACEMETHODIMP PreCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) override { return S_OK; }
    IFACEMETHODIMP PostCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    IFACEMETHODIMP PreMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) override { return S_OK; }
    IFACEMETHODIMP PostMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    IFACEMETHODIMP PreNewItem(DWORD, IShellItem*, LPCWSTR) override { return S_OK; }
    IFACEMETHODIMP PostNewItem(DWORD, IShellItem*, LPCWSTR, LPCWSTR, DWORD, HRESULT, IShellItem*) override { return S_OK; }
    IFACEMETHODIMP UpdateProgress(UINT, UINT) override { return S_OK; }
    IFACEMETHODIMP ResetTimer() override { return S_OK; }
    IFACEMETHODIMP PauseTimer() override { return S_OK; }
    IFACEMETHODIMP ResumeTimer() override { return S_OK; }
};

inline unsigned recycleFiles(HWND owner, const std::vector<std::wstring>& files) {
    using namespace Microsoft::WRL;
    auto result = Make<RecycleResult>();
    if (!result) return 0;
    constexpr DWORD recycleOnDelete = 0x00080000;
    for (const auto& file : files) {
        ComPtr<IFileOperation> op;
        ComPtr<IShellItem> item;
        if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&op))) ||
            FAILED(op->SetOperationFlags(FOF_ALLOWUNDO | recycleOnDelete | FOF_SILENT | FOF_NOERRORUI |
                                         FOF_NOCONFIRMATION | FOF_WANTNUKEWARNING)) ||
            FAILED(SHCreateItemFromParsingName(file.c_str(), nullptr, IID_PPV_ARGS(&item)))) continue;
        op->SetOwnerWindow(owner);
        if (SUCCEEDED(op->DeleteItem(item.Get(), result.Get()))) op->PerformOperations();
    }
    return result->count;
}
