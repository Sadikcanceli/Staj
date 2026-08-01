# -*- coding: utf-8 -*-
"""
generator.py - Istem ve Uretim (Prompting & Generation) Modulu
================================================================
Bulunan en benzer parcalari ve kullanici sorusunu birlestirerek
halusinasyonu engelleyecek bir istem (prompt) olusturur ve
Google Gemini API ile cevap uretir.
Hazir kutuphane KULLANILMAZ - tamamen elle yazilmistir.
"""

import time
import requests
from config import GEMINI_GENERATE_URL


def build_rag_prompt(query: str, context_chunks: list[dict]) -> str:
    """
    Bulunan en benzer parcalari ve kullanici sorusunu birlestirerek
    halusinasyonu engelleyecek sekilde bir istem (prompt) olusturur.

    Prompt Muhendisligi Kurallari:
    - Modele sadece verilen baglam (context) ile cevap vermesi soylenir.
    - Baglamda bilgi yoksa "Bilgi bulunamadi" demesi istenir.
    - Uydurma bilgi uretmesi yasaklanir (halusunasyon engelleme).

    Parametreler:
        query:          Kullanicinin sorusu
        context_chunks: Benzerlik aramasiyla bulunan parcalar

    Dondurur:
        str: LLM'e gonderilecek hazir istem
    """
    context_text = "\n\n---\n\n".join(
        [
            f"[Parca #{c['index']} - Benzerlik: {c['score']:.4f}]\n{c['chunk']}"
            for c in context_chunks
        ]
    )

    prompt = f"""Sen bir bilgi asistanisin. Asagida sana verilen BAGLAM bilgisini kullanarak
kullanicinin sorusuna TURKCE olarak cevap ver.

KRITIK KURALLAR:
1. SADECE asagidaki baglamdaki bilgileri kullan.
2. Baglamda olmayan bilgiyi ASLA uydurma.
3. Eger baglamda soruyla ilgili yeterli bilgi yoksa, tam olarak sunu yaz:
   "Bilgi bulunamadi: Verilen baglamda bu soruya cevap verecek yeterli bilgi bulunmamaktadir."
4. Cevabini acik, net ve anlasilir sekilde yaz.

========================================
BAGLAM (CONTEXT):
========================================
{context_text}

========================================
KULLANICI SORUSU:
========================================
{query}

========================================
CEVABIN:
========================================
"""
    return prompt


def generate_answer(prompt: str, max_retries: int = 5) -> str:
    """
    Olusturulan istemi Google Gemini API'ye gondererek cevap uretir.
    Rate limit (429) hatalarinda otomatik olarak bekleyip tekrar dener.

    Parametreler:
        prompt:      LLM'e gonderilecek istem metni
        max_retries: Maksimum tekrar deneme sayisi

    Dondurur:
        str: Modelin urettigi cevap
    """
    headers = {"Content-Type": "application/json"}
    payload = {
        "contents": [{"parts": [{"text": prompt}]}],
        "generationConfig": {
            "temperature": 0.2,
            "topK": 40,
            "topP": 0.8,
            "maxOutputTokens": 1024,
        },
    }

    for attempt in range(max_retries):
        response = requests.post(
            GEMINI_GENERATE_URL, headers=headers, json=payload
        )

        if response.status_code == 200:
            break
        elif response.status_code == 429:
            wait_time = (attempt + 1) * 20
            print(
                f"  >> Rate limit asildi. {wait_time} sn bekleniyor... "
                f"(Deneme {attempt+1}/{max_retries})"
            )
            time.sleep(wait_time)
        else:
            raise Exception(
                f"Generation API hatasi (HTTP {response.status_code}): "
                f"{response.text}"
            )
    else:
        raise Exception(
            f"Generation API: {max_retries} deneme sonrasi hala rate limit. "
            f"Lutfen birkac dakika bekleyip tekrar deneyin."
        )

    result = response.json()

    try:
        answer = result["candidates"][0]["content"]["parts"][0]["text"]
    except (KeyError, IndexError):
        answer = "Cevap uretilemedi. API yaniti beklenmeyen formatta."

    return answer
