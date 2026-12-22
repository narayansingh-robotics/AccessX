#pragma once

// Copy this file to config.h and replace the placeholder bytes with the
// UID of your own authorized card. config.h is listed in .gitignore, so
// your real card UID is never committed to the repository.
//
// To find your card's UID, upload the sketch once and watch the Serial
// Monitor (115200 baud) while scanning the card: it prints the UID bytes.
//
// NOTE: a UID that was previously committed to a public repository must be
// treated as exposed. Removing it from the latest code does not remove it
// from git history -- use a different card for any real door.
static const byte AUTHORIZED_UID[] = {0x00, 0x00, 0x00, 0x00};
