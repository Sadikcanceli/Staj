"""Pydantic modelleri — API istek ve yanıt şemaları."""
from pydantic import BaseModel
from typing import List, Dict, Any


class ChatRequest(BaseModel):
    user_id: str
    message: str


class ChatResponse(BaseModel):
    status: str
    persona: str
    reply: str
    retrieved_context: list[str]
    chunks_info: List[Dict[str, Any]] = []
