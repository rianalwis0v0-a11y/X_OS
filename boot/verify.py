import torch
from voice.recorder import record_audio
from voice.matcher import create_embedding, compare_embeddings


VOICE_PROFILE = "voice/voices/user.pt"
TEST_AUDIO = "voice/voices/test.wav"


def verify():
    print("=== DeskMate Voice Verification ===")

    record_audio(
        TEST_AUDIO,
        duration=5
    )

    print("Loading saved voice profile...")

    saved_voice = torch.load(
        VOICE_PROFILE
    )

    print("Checking voice...")

    new_voice = create_embedding(
        TEST_AUDIO
    )

    score = compare_embeddings(
        saved_voice,
        new_voice
    )

    print(f"Similarity score: {score:.3f}")

    if score > 0.55:
        print("✓ Voice matched! Welcome back.")
    else:
        print("✗ Voice not recognized.")


if __name__ == "__main__":
    verify()
