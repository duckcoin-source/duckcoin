#include <iostream>
#include <stdint.h>

#include <chainparams.h>
#include "consensus/merkle.h"
#include "primitives/block.h"
#include "script/script.h"
#include "crypto/hash.h"
#include "util/strencodings.h"
#include "arith_uint256.h"

CBlock CreateGenesisBlock(const char* pszTimestamp, const CScript& genesisOutputScript,
                          uint32_t nTime, uint32_t nNonce, uint32_t nBits, int32_t nVersion,
                          const CAmount& genesisReward);

int main() {

    // MODIFY THESE TO MATCH YOUR CHAINPARAMS
    const char* pszTimestamp = "MyCoin Launch 01/Jan/2025 - A new blockchain begins.";
    uint32_t nTime = 1735689600;
    uint32_t nBits = 0x1e0ffff0;
    uint32_t nVersion = 1;
    CAmount genesisReward = 50 * COIN;

    CScript genesisOutputScript = CScript() << OP_CHECKSIG;

    CBlock genesis = CreateGenesisBlock(pszTimestamp, genesisOutputScript,
                                        nTime, 0, nBits, nVersion, genesisReward);

    arith_uint256 hashTarget;
    hashTarget.SetCompact(nBits);

    std::cout << "Searching for genesis block...\n";

    while (true) {
        uint256 hash = genesis.GetHash();

        if (UintToArith256(hash) <= hashTarget) {
            std::cout << "Found!\n";
            std::cout << "Nonce: " << genesis.nNonce << std::endl;
            std::cout << "Hash: " << hash.ToString() << std::endl;
            std::cout << "Merkle: " << genesis.hashMerkleRoot.ToString() << std::endl;
            break;
        }
        genesis.nNonce++;
    }
}
