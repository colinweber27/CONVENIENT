#ifndef CONVENIENT_GIBUU_FINAL_STATE_MOMENTUM_DICTIONARY_H
#define CONVENIENT_GIBUU_FINAL_STATE_MOMENTUM_DICTIONARY_H

#include "TClass.h"
#include "TClassTable.h"
#include "TString.h"
#include "TSystem.h"
#include "TUUID.h"
#include "TVirtualCollectionProxy.h"

#include <iostream>
#include <typeinfo>
#include <vector>

inline bool load_gibuu_momentum_dictionary()
{
	const auto has_compiled_proxy = [] {
		const auto dictionary = TClassTable::GetDict(typeid(std::vector<std::vector<float>>));
		auto* type = dictionary ? dictionary() : nullptr;
		auto* proxy = type ? type->GetCollectionProxy() : nullptr;
		return proxy && !(proxy->GetProperties() & TVirtualCollectionProxy::kIsEmulated);
	};
	if (has_compiled_proxy()) return true;

	// Build with the active ROOT and isolate each process from old ACLiC binaries.
	const TString source = TString(gSystem->DirName(__FILE__)) + "/FinalStateMomentumDictionary.C";
	TString library = TString("GiBUUFinalStateMomentum_") + TUUID().AsString();
	library.ReplaceAll("-", "_");
	if (gSystem->CompileMacro(source, "-", library, gSystem->TempDirectory())
	    && has_compiled_proxy()) {
		return true;
	}

	std::cerr << "GiBUU: ROOT could not load a compiled dictionary for "
	             "std::vector<std::vector<float>>. No output file was created.\n";
	return false;
}

#endif
