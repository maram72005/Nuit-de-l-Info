/**
  ******************************************************************************
  * @file    meteo_data_params.c
  * @author  AST Embedded Analytics Research Platform
  * @date    2025-12-05T11:16:10+0100
  * @brief   AI Tool Automatic Code Generator for Embedded NN computing
  ******************************************************************************
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

#include "meteo_data_params.h"


/**  Activations Section  ****************************************************/
ai_handle g_meteo_activations_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(NULL),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};




/**  Weights Section  ********************************************************/
AI_ALIGNED(32)
const ai_u64 s_meteo_weights_array_u64[178] = {
  0x429661af41421298U, 0xbdae9a05447e0f93U, 0x3c005c21bd023283U, 0x3ccec4053ccc4facU,
  0xbd0dbfaebc5e1f1bU, 0x3ce789963c2fbabcU, 0x3cdbae603cb083e9U, 0x3d19ac6abd28f833U,
  0x3cf1621dbce25a09U, 0xbcf5c08d3c92912cU, 0xbb97be563d7a1db3U, 0xbcc5f5463cf4412dU,
  0x3cbbdaa5bc6eae1fU, 0xbd404bfabc8bf35fU, 0x3cdc796fbcefbf51U, 0x3ca93195bd205aeeU,
  0x3abc3f663d3eaecdU, 0x3c7a60cbbccb82efU, 0x3cff1e1a3cce79f0U, 0xbabde57ebce69534U,
  0xbb8011c0bced4998U, 0xbc160cd9bd4acac1U, 0x3cfb61873b595769U, 0x3d082be9bcf9217dU,
  0xb862cc2dbc9781d5U, 0x3aa8cc42bd2c3d58U, 0x3aa957a63cb3f82cU, 0x3e72dc32be531d5aU,
  0xbd3f953c3e70239aU, 0xbcdd2724be18942fU, 0x3e943ac5bdc10556U, 0x3ea97a38bddacd50U,
  0x3eb23a11be28a3fdU, 0xbe9dcb6bbda4b820U, 0x3e76e2623ea1d778U, 0xbecd3ad33e0e8355U,
  0x3e50d2b63e852c75U, 0x3d02a3133ddad172U, 0xbd4de706be0571f9U, 0xbf122716bf1dc4acU,
  0xbef6e6b1bef4f2ebU, 0x3f2132aa3e676d45U, 0x3cd6047f3c55267dU, 0x3ea1458bbc0e7e56U,
  0xbea989873eb87fdfU, 0x3f2c6d5abe9cd318U, 0x3f06c684bddde3c1U, 0x3e22d121be73137eU,
  0x3f213c4f3ea31dfcU, 0x3ed117e33e5cfcdbU, 0xbe8f5d6fbdcc4b1cU, 0xbeb62dbf3e698dd2U,
  0xbed936953eda00deU, 0x3e21d4033d31b5bbU, 0x3f11a95f3e9a9dfeU, 0xbdc443bebd477b1dU,
  0x3e15bd733e41607eU, 0xbed75d44bec4337bU, 0xbec975803eb0a745U, 0x3e6a4437bd70868aU,
  0x3c850158bed6e7a8U, 0x3e33d54a3df6e217U, 0xbd34d109bebf8ed1U, 0xbf05c1673ebb655aU,
  0xbe65a6913ea22196U, 0x3ecbd1563ebe4545U, 0x3e95e544bd9c0c59U, 0x3ef012b0bea9d3e3U,
  0xbb122d9b3ea808c3U, 0x3e48d80e3e55824dU, 0x3f0964d2bd949568U, 0x3eeac370be856b44U,
  0x3f2678d73e2cac19U, 0x3f3836d43e1ac1d8U, 0x3e42955ebea48931U, 0x3ed00536bdb7b14eU,
  0xbd8e1eb13f08b7feU, 0x3eedd37f3e27d11fU, 0x3ee396dcbcf2da64U, 0x3dd9c2fabe377bd5U,
  0x3dfce2453e25e0e0U, 0x3d0af5163e587bd4U, 0xbe69f381bda38a84U, 0x3ee11775bd676800U,
  0xbde271d8bb84ca64U, 0x3f62e49e3e16732eU, 0x3f0121133cabb03bU, 0x3e27e752be0dde6fU,
  0x3ec3f23cbd818526U, 0xbee76a163e32f51eU, 0xbec3f638be01a087U, 0xbd7446c0bcba2a67U,
  0xbe2e3c6bbe8c1eacU, 0xbe123ff9be2cf913U, 0x3e13ab2c3e702bdaU, 0xbe3eb346bc74338dU,
  0x3db3a8103e303c7aU, 0xbea0b135beb4cfbaU, 0xbe6c31b4be83dd86U, 0xbe367302bf06230dU,
  0xbe9c1211be04137bU, 0xbd9b91013e567b7dU, 0x3db28e173e18ab13U, 0x3d45e346bea5bd66U,
  0xbec1e1f8bcc4e1e3U, 0xbd8376c23e8a4d6dU, 0xbe9039603eb44d3dU, 0x3e31a1763efa4fc9U,
  0x3edfaebabebf807fU, 0x3ddfe87f3e75a376U, 0x3e0c3803be91fd54U, 0xbe2bc2263e5152daU,
  0xbea90502be86e2f2U, 0xbd19ccaf3d50cc39U, 0xbde811c2be2cac6bU, 0x3f1a7b733e016961U,
  0xbe73e0c83ee36992U, 0x3f52a146bde61efaU, 0x3ef4f1b5bdf90ef7U, 0x3f2b40933d63ae75U,
  0xbc8593733e436fe8U, 0x3f14ef3bbee6a28aU, 0x3ef02aeebe05a2caU, 0x3ecf6653bdefc876U,
  0x3cc8a5b63e8e07f8U, 0x3ea57e99bdc576e9U, 0x3db7cfff3e3c1fb2U, 0x3f3159ecbdcc0151U,
  0x3e2484c73ea179f2U, 0xbd5f3692bd850c9eU, 0xbefb5720be3be720U, 0xbea9b5aa3e27526cU,
  0x3edbe5453dbe71edU, 0x3e24a8d93d552c70U, 0xbedbda83bf1a37b6U, 0xbeea33603e62c646U,
  0xbf081996be0f4e75U, 0xbed1253abd80462fU, 0xbddc22a0bda1ced8U, 0xbebbaff73ec5a36fU,
  0xbe83028cbeffbaceU, 0x3c6bd2a23ea7dccbU, 0xbde7c235be7b8938U, 0xbf381b723edbd24aU,
  0xbe185194bd1d11f8U, 0xbead8f2c3e5af87eU, 0xbd3c2a9dbeb28523U, 0xbd0c3adfbc6bc67aU,
  0x3eb4aafebd57c827U, 0xbaaf9bf2beb7bb89U, 0xbe4520a33e7f9d35U, 0xbe7769063b93b3f8U,
  0x3e6f92dbbeb4a6a7U, 0xbe8199c33ca680e0U, 0x3dba19cf3edd08f1U, 0x3e3b164b3e6ef288U,
  0x3efcd80cbed70ac7U, 0x3e3618503e85e940U, 0x3d93b367bd0a8b21U, 0xbe9059663daa5367U,
  0x3dd0095c3c89428fU, 0x3d8775fa3e77fb6fU, 0xbe12cf833d6b97d3U, 0x3dee69eabd1a72a1U,
  0xbc72708b3dc8ffbbU, 0xbdc8d337be05ae00U, 0x3d2d2b5c3d9c48b8U, 0x3debcea93e46b82dU,
  0xbdb2336c3ddb655bU, 0x3f489cd73cfdc5f0U, 0xbe4b32a5bed79532U, 0xbecbc5c13f27930cU,
  0xbe9df24dbeb1d92dU, 0x3eb536d33ded7881U, 0xbeee1c003e7fca7cU, 0x3f28be54be908605U,
  0x3c5773d23efb88edU, 0x3d722a583e834263U,
};


ai_handle g_meteo_weights_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(s_meteo_weights_array_u64),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};

