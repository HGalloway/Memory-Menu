#include "Show.h"
Show::Show(ArrayList* list) {
	listInstance = list;
}

// How can we output not only this output but the menu better? | ANSI escape sequences? https://www.google.com/search?q=refreshing+terminal+output+c%2B%2B&sca_esv=45602a52690a103b&sxsrf=AE3TifMzzj6tlwDcyLkv5n38whHP8elpNQ%3A1764920101094&ei=JYsyaea_BbGywt0PrMi6uQw&ved=0ahUKEwim5rrd96WRAxUxmbAFHSykLscQ4dUDCBE&uact=5&oq=refreshing+terminal+output+c%2B%2B&gs_lp=Egxnd3Mtd2l6LXNlcnAaAhgCIh5yZWZyZXNoaW5nIHRlcm1pbmFsIG91dHB1dCBjKysyBRAhGKABMgUQIRigATIFECEYoAEyBRAhGJ8FMgUQIRifBTIFECEYnwUyBRAhGJ8FMgUQIRifBUiThQFQ91JYsIMBcAF4AZABAZgBmwGgAccWqgEEMjQuNrgBA8gBAPgBAZgCHqACvxaoAhDCAgcQIxjqAhgnwgINEC4YgAQYigUY6gIYJ8ICDRAjGIAEGIoFGOoCGCfCAhcQABiABBiKBRiRAhjnBhjqAhi0AtgBAcICBBAjGCfCAgsQABiABBiKBRiRAsICCBAAGIAEGLEDwgIREC4YgAQYsQMYgwEYxwEY0QPCAgoQABiABBiKBRhDwgIIEC4YgAQYsQPCAhoQLhiABBiKBRiNBhixAxiDARjHARivARiOBcICCxAAGIAEGLEDGIMBwgIOEC4YgAQYxwEYrwEYjgXCAgUQABiABMICERAAGIAEGIoFGI0GGLEDGIMBwgINEAAYgAQYigUYQxixA8ICCxAAGIAEGLEDGMkDwgIOEC4YrwEYxwEYgAQYjgXCAggQABiABBiSA8ICDhAAGIsDGOQGGN0G2AECwgIUEC4YgwEYrwEYxwEYsQMYgAQYjgXCAg0QABiABBixAxiDARgKwgIIEC4YgAQY5QTCAgsQLhiABBixAxjlBMICIxAuGIMBGK8BGMcBGLEDGIAEGI4FGJcFGNwEGN4EGOAE2AEBwgIREC4YgAQYsQMYgwEYxwEYrwHCAgYQABgWGB7CAggQABiABBiiBMICBRAAGO8FwgILEAAYgAQYigUYhgPCAgUQIRirApgDCuIDBBgBIF3iAwQYAiBe4gMEGAAgX-IDBBgAIGDiAwQYACBh4gMEGAAgYroGBggBEAEYAboGBAgCGB6SBwQyMS45oAem7gGyBwQyMC45uAe0FsIHCTAuMTMuMTYuMcgHag&sclient=gws-wiz-serp
void Show::execute() { // trace why we end up getting an extra index on output, even when array is seemingly full
	int size = listInstance->getArraySize();
    std::string popped;
    std::cout << "| ";
    for (int i = 0; i <= size - 1; i++) {
        popped = listInstance->getElement(i);
        std::cout << popped << " | ";
    }
    std::cout << std::endl;
}

void Show::help() {

}

Show::~Show() {

}