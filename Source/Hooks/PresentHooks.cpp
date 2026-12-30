#include "PresentHooks.h"
#include <Core/Logger.h>
#include <Renderer/CommandQueues.h>

void STDMETHODCALLTYPE PresentHooks::executeDetour(ID3D12CommandQueue* queue, UINT count, ID3D12CommandList* const* lists) {
    CommandQueues::remember(queue);
    originalExecute(queue, count, lists);
}

bool PresentHooks::install() {
    const GraphicsProbe::Addresses addresses = GraphicsProbe::find();
    if (addresses.executeCommandLists) HookManager::create("CommandQueue::ExecuteCommandLists", addresses.executeCommandLists, &executeDetour, &originalExecute);
    bool installed = addresses.directX11.present && SwapChainHooks<0>::install(addresses.directX11);
    const bool sharesCode = installed && addresses.directX11.present == addresses.directX12.present;
    if (addresses.directX12.present && !sharesCode) installed |= SwapChainHooks<1>::install(addresses.directX12);
    if (!installed) Logger::error("No usable DirectX swap chain was found");
    return installed;
}
